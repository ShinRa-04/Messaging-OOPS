#pragma once

#include <QDialog>
#include "client.h" // NEW: Include Client header

// NEW: Forward declare
class QLineEdit;
class QPushButton;
class QLabel;

class CreateChatDialog : public QDialog
{
    Q_OBJECT

public:
    // NEW: Modified constructor
    explicit CreateChatDialog(Client *client, QWidget *parent = nullptr);
    ~CreateChatDialog();

private slots:
    // NEW: Slot for the "Create" button
    void on_createButton_clicked();

private:
    // NEW: Remove 'Ui' and add pointers
    QLineEdit *m_ipAddressEdit;
    QLabel *m_chatCodeLabel;
    QPushButton *m_createButton;
    Client *m_client;
    QString m_chatId;
};