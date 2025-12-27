#pragma once

#include <QDialog>
#include "client.h" // FIX: Include Client header

// NEW: Forward declare classes we will use
class QLineEdit;
class QPushButton;

class JoinChatDialog : public QDialog
{
    Q_OBJECT

public:
    // FIX: Modified constructor to accept the Client
    explicit JoinChatDialog(Client *client, QWidget *parent = nullptr);
    ~JoinChatDialog();

private slots:
    // NEW: Slot for our button
    void on_joinButton_clicked();

private:
    // NEW: Remove 'Ui' and add pointers for our controls
    QLineEdit *m_ipAddressEdit;
    QLineEdit *m_chatCodeEdit;
    QPushButton *m_joinButton;
    Client *m_client;
};