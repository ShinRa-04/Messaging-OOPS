#include "joinchatdialog.h"
#include "utils/network_config.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>

// FIX: Update constructor to match header
JoinChatDialog::JoinChatDialog(Client *client, QWidget *parent) :
    QDialog(parent),
    m_client(client) // FIX: Initialize member
{
    setWindowTitle("Join Chat");
    
    // NEW: Create UI elements in code
    m_ipAddressEdit = new QLineEdit("192.168.137.1", this);
    m_chatCodeEdit = new QLineEdit(this);
    m_chatCodeEdit->setPlaceholderText("Enter Chat Code");
    m_joinButton = new QPushButton("Join Chat", this);

    // NEW: Create layout
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Server IP:", this));
    layout->addWidget(m_ipAddressEdit);
    layout->addWidget(new QLabel("Chat Code:", this));
    layout->addWidget(m_chatCodeEdit);
    layout->addStretch();
    layout->addWidget(m_joinButton);
    
    setLayout(layout);
    resize(300, 150);

    // NEW: Connect the button to our slot
    connect(m_joinButton, &QPushButton::clicked, this, &JoinChatDialog::on_joinButton_clicked);
}

JoinChatDialog::~JoinChatDialog()
{
    // No 'delete ui'
}

// NEW: Logic for handling the join button click
void JoinChatDialog::on_joinButton_clicked()
{
    QString ip = m_ipAddressEdit->text().trimmed();
    QString code = m_chatCodeEdit->text().trimmed();

    if (ip.isEmpty() || code.isEmpty()) {
        QMessageBox::warning(this, "Error", "IP Address and Chat Code cannot be empty.");
        return;
    }

    // Disable UI while connecting
    m_joinButton->setEnabled(false);
    m_joinButton->setText("Connecting...");

    // Connect to host. MainWindow will hear the "chatJoined" signal.
    m_client->connectToHost(ip, NetworkConfig::DefaultPort);
    
    // Wait up to 3 seconds for the connection.
    if (!m_client->isConnected()) {
        m_client->socket()->waitForConnected(3000);
    }

    if (m_client->isConnected()) {
        // Now send the JOIN command
        m_client->joinChat(code);
        
        // The MainWindow will catch the "chatJoined" signal and switch views.
        // We just close this dialog.
        accept(); // Close the dialog
    } else {
        // --- THIS IS THE CORRECTED LINE ---
        QMessageBox::critical(this, "Connection Failed", "Could not connect to server at " + ip);
        // ----------------------------------
        
        m_joinButton->setEnabled(true);
        m_joinButton->setText("Join Chat");
    }
}