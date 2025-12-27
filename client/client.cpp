#include "client.h"
#include <QHostAddress>
#include <QTextStream>

Client::Client(QObject *parent) : QObject(parent) {
    m_socket = new QTcpSocket(this);
    m_socket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
    connect(m_socket, &QTcpSocket::connected, this, &Client::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    connect(m_socket, qOverload<QAbstractSocket::SocketError>(&QTcpSocket::errorOccurred),
            this, &Client::onSocketErrorOccurred);
}

Client::~Client() {}

void Client::disconnectFromServer() {
    if (m_socket->isOpen()) {
        m_socket->disconnectFromHost();
        if (m_socket->state() != QAbstractSocket::UnconnectedState) {
            m_socket->waitForDisconnected(1000);
        }
    }
}

bool Client::isConnected() const {
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

void Client::connectToHost(const QString &host, quint16 port) {
    if (m_socket->isOpen()) {
        m_socket->disconnectFromHost();
    }
    m_socket->connectToHost(host, port);
}

void Client::createChat(const QString &chatId) {
    if (!m_socket->isOpen()) {
        emit errorOccurred("Not connected to server.");
        return;
    }
    m_pendingChatId = chatId;
    sendRaw(QString("CREATE:%1").arg(chatId));
}

void Client::joinChat(const QString &chatId) {
    if (!m_socket->isOpen()) {
        emit errorOccurred("Not connected to server.");
        return;
    }
    m_pendingChatId = chatId;
    sendRaw(QString("JOIN:%1").arg(chatId));
}

void Client::sendMessage(const QString &chatId, const QString &text) {
    if (!m_socket->isOpen()) {
        emit errorOccurred("Not connected.");
        return;
    }
    QString sanitized = text;
    sanitized.replace('\n', ' ');
    QString line = QString("MSG:%1:%2").arg(chatId, sanitized);
    sendRaw(line);
}

// --- THIS IS NOW PUBLIC ---
void Client::sendRaw(const QString &line) {
    if (!m_socket->isOpen()) {
        emit errorOccurred("Socket not open");
        return;
    }
    QByteArray out = line.toUtf8();
    out.append('\n');
    m_socket->write(out);
    m_socket->flush();
}

void Client::onConnected() {
    emit connectedToServer();
}

void Client::onDisconnected() {
    emit disconnectedFromServer();
}

// --- THIS FUNCTION IS MODIFIED ---
void Client::onReadyRead() {
    while (m_socket->canReadLine()) {
        QString s = QString::fromUtf8(m_socket->readLine().trimmed());
        
        if (s.startsWith("INFO:")) 
            emit infoMessage(s.mid(5));
        else if (s.startsWith("JOINED:") || s.startsWith("CHATJOINED:"))
            emit chatJoined(s.section(':', 1));
        // --- ADD THIS ELSE IF ---
        else if (s.startsWith("CHAT_STARTED:"))
            emit chatStarted(s.section(':', 1));
        // --- END OF ADDITION ---
        else if (s.startsWith("MSG:")) {
            QStringList parts = s.split(':');
            if (parts.size() >= 3) emit messageReceived(parts[1], parts.mid(2).join(":"));
        } else emit infoMessage(s);
    }
}

void Client::onSocketErrorOccurred(QAbstractSocket::SocketError socketError) {
    Q_UNUSED(socketError);
    emit errorOccurred(m_socket->errorString());
}