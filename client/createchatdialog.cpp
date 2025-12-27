#include "createchatdialog.h"
#include "utils/chatid_generator.h" //
#include "utils/network_config.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>

// NEW: Update constructor
CreateChatDialog::CreateChatDialog(Client *client, QWidget *parent) :
    QDialog(parent),
    m_client(client) // NEW: Initialize member
{
    setWindowTitle("Create Chat");
    
    // NEW: Generate Chat ID
    m_chatId = ChatIdGenerator::generate();

    // NEW: Create UI elements in code
    m_ipAddressEdit = new QLineEdit("192.168.137.1", this);
    m_chatCodeLabel = new QLabel(m_chatId, this);
    m_chatCodeLabel->setTextInteractionFlags(Qt::TextSelectableByMouse); // Make it copyable
    m_createButton = new QPushButton("Create & Connect", this);

    // NEW: Create layout
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Server IP:", this));
    layout->addWidget(m_ipAddressEdit);
    layout->addWidget(new QLabel("Your Chat Code:", this));
    layout->addWidget(m_chatCodeLabel);
    layout->addStretch();
    layout->addWidget(m_createButton);

    setLayout(layout);
    resize(300, 150);

    // NEW: Connect button to slot
    connect(m_createButton, &QPushButton::clicked, this, &CreateChatDialog::on_createButton_clicked);
}

CreateChatDialog::~CreateChatDialog()
{
    // No 'delete ui'
}

// NEW: Logic for handling the create button click
void CreateChatDialog::on_createButton_clicked()
{
    QString ip = m_ipAddressEdit->text().trimmed();
    if (ip.isEmpty()) {
        QMessageBox::warning(this, "Error", "IP Address cannot be empty.");
        return;
    }
    
    m_createButton->setEnabled(false);
    m_createButton->setText("Connecting...");

    m_client->connectToHost(ip, NetworkConfig::DefaultPort);

    // Wait up to 3 seconds for connection
    if (!m_client->isConnected()) {
        m_client->socket()->waitForConnected(3000);
    }

    if (m_client->isConnected()) {
        // Send CREATE command
        m_client->createChat(m_chatId);
        
        // The server will send "INFO:Waiting for participant..."
        // and then "CHATJOINED:..." when B joins.
        // We close this dialog. MainWindow will handle the signals.
        accept();
    } else {
        QMessageBox::critical(this, "Connection Failed", "Could not connect to server at " + ip);
        m_createButton->setEnabled(true);
        m_createButton->setText("Create & Connect");
    }
}