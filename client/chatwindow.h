#pragma once

#include <QWidget>
#include "client.h"

class QTextEdit;
class QLineEdit;
class QPushButton;

class ChatWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWindow(Client *client, const QString &chatId, QWidget *parent = nullptr);
    ~ChatWindow();

signals:
    void leftChat();

private slots:
    void onSendClicked();
    void onMessageReceived(const QString &sender, const QString &text);
    void onInfoMessage(const QString &msg);

    // --- ADD THIS NEW SLOT ---
    void onChatStarted(const QString &chatId);

private:
    void appendMessage(const QString &message);

    Client *m_client;
    QString m_chatId;
    QTextEdit *m_chatDisplay;
    QLineEdit *m_messageInput;
    QPushButton *m_sendButton;
    QPushButton *m_leaveButton;
};