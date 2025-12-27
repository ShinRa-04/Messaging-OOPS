#include "chatwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>

ChatWindow::ChatWindow(Client *client, const QString &chatId, QWidget *parent)
    : QWidget(parent), m_client(client), m_chatId(chatId)
{
    setWindowTitle("Chat Room: " + m_chatId);

    m_chatDisplay = new QTextEdit(this);
    m_chatDisplay->setReadOnly(true);

    m_messageInput = new QLineEdit(this);
    m_messageInput->setPlaceholderText("Type a message...");

    m_sendButton = new QPushButton("Send", this);
    m_leaveButton = new QPushButton("Leave Chat", this);

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->addWidget(m_chatDisplay, 1); 
    auto *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(m_messageInput, 1);
    inputLayout->addWidget(m_sendButton);
    rootLayout->addLayout(inputLayout);
    rootLayout->addWidget(m_leaveButton);
    setLayout(rootLayout);
    resize(500, 400);

    // --- START OF MODIFICATIONS ---
    
    // 1. Disable input controls by default
    m_messageInput->setEnabled(false);
    m_sendButton->setEnabled(false);
    appendMessage("--- Waiting for other client to connect... ---");

    // 2. Connect UI signals
    connect(m_sendButton, &QPushButton::clicked, this, &ChatWindow::onSendClicked);
    connect(m_messageInput, &QLineEdit::returnPressed, this, &ChatWindow::onSendClicked);
    connect(m_leaveButton, &QPushButton::clicked, this, &ChatWindow::leftChat);

    // 3. Connect to Client signals
    connect(m_client, &Client::messageReceived, this, &ChatWindow::onMessageReceived);
    connect(m_client, &Client::infoMessage, this, &ChatWindow::onInfoMessage);
    
    // 4. Connect the new CHAT_STARTED signal
    connect(m_client, &Client::chatStarted, this, &ChatWindow::onChatStarted);
    
    // 5. Send the ACK_JOIN ping *back* to the server
    m_client->sendRaw("ACK_JOIN:" + m_chatId);
    
    // --- END OF MODIFICATIONS ---
}

ChatWindow::~ChatWindow()
{
    disconnect(m_client, &Client::messageReceived, this, &ChatWindow::onMessageReceived);
    disconnect(m_client, &Client::infoMessage, this, &ChatWindow::onInfoMessage);
    // --- ADD THIS ---
    disconnect(m_client, &Client::chatStarted, this, &ChatWindow::onChatStarted);
}

// --- ADD THIS NEW FUNCTION ---
void ChatWindow::onChatStarted(const QString &chatId)
{
    if (chatId != m_chatId) return; // Not for us
    
    appendMessage("--- Both clients connected. You can now chat! ---");
    m_messageInput->setEnabled(true);
    m_sendButton->setEnabled(true);
    m_messageInput->setFocus();
}
// --- END OF NEW FUNCTION ---

void ChatWindow::onSendClicked()
{
    QString text = m_messageInput->text().trimmed();
    if (text.isEmpty()) {
        return;
    }
    
    // Client::sendMessage already prefixes with "MSG:"
    // But our server implementation is simpler, let's fix.
    // The server expects "MSG:text"
    m_client->sendRaw("MSG:" + text);
    
    appendMessage("You: " + text);
    m_messageInput->clear();
}

void ChatWindow::onMessageReceived(const QString &sender, const QString &text)
{
    Q_UNUSED(sender); 
    appendMessage("Other: " + text);
}

void ChatWindow::onInfoMessage(const QString &msg)
{
    appendMessage("--- " + msg + " ---");
}

void ChatWindow::appendMessage(const QString &message)
{
    m_chatDisplay->append(message);
}