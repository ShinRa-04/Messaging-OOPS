#pragma once

#include <QObject>
#include <QTcpSocket>

class Client : public QObject {
    Q_OBJECT

public:
    explicit Client(QObject *parent = nullptr);
    ~Client();

    void connectToHost(const QString &host, quint16 port);
    void createChat(const QString &chatId);
    void joinChat(const QString &chatId);
    void sendMessage(const QString &chatId, const QString &text);
    
    void disconnectFromServer();
    bool isConnected() const;
    QTcpSocket* socket() const { return m_socket; }
    
    // --- ADD THIS NEW FUNCTION ---
    // Public function to send raw commands like ACK
    void sendRaw(const QString &line);

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void chatJoined(const QString &chatId);
    
    // --- ADD THIS NEW SIGNAL ---
    void chatStarted(const QString &chatId);
    
    void messageReceived(const QString &sender, const QString &text);
    void infoMessage(const QString &msg);
    void errorOccurred(const QString &msg);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onSocketErrorOccurred(QAbstractSocket::SocketError socketError);

private:
    // sendRaw is now public
    QTcpSocket *m_socket;
    QString m_pendingChatId;
};