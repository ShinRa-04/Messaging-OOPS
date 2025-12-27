#pragma once

#include <QMainWindow>
#include "client.h" //

class QStackedWidget;
class QWidget;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    Client* getClient() const;

private slots:
    void onCreateClicked();
    void onJoinClicked();
    
    // NEW: Slots to handle client signals
    void onChatJoined(const QString &chatId);
    void onClientError(const QString &msg);

private:
    void setStatus(const QString &s);

    QStackedWidget *stack;
    QWidget *homeWidget;
    QLabel *statusLabel;
    Client *client;
};