#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "chatroom.h"

class Server {
public:
    Server(const std::string& ip = "0.0.0.0", int port = 8080);
    ~Server();

    void start(); // main loop (blocking)

private:
    std::string bind_ip_;
    int port_;

    // Active chat rooms: chat_id -> ChatRoom
    std::unordered_map<std::string, std::shared_ptr<ChatRoom>> active_chats_;

    // socket variables (platform-specific)
    int listen_sock_;

    void initSocket();
    void closeSocket();
    void acceptLoop();
    void handleNewConnection(int client_sock);
    std::string recvLine(int sock);
    void sendLine(int sock, const std::string& line);
};
