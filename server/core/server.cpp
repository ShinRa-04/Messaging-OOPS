#include "server.h"
#include "clientsession.h"
#include "utils/string_utils.h"
#include "utils/timestamp.h"
#include "utils/file_manager.h"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <cstring>
#include <thread>
#include <chrono>

// ... (includes and platform init/cleanup functions are unchanged) ...
#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using socklen_t = int;
  #pragma comment(lib, "Ws2_32.lib")
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <fcntl.h>
#endif

static void platform_cleanup() {
#ifdef _WIN32
    WSACleanup();
#endif
}

static void platform_init() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
#endif
}

Server::Server(const std::string& ip, int port)
    : bind_ip_(ip), port_(port), listen_sock_(-1) {
    platform_init();
    initSocket();
}

Server::~Server() {
    closeSocket();
    platform_cleanup();
}

// ... (initSocket, closeSocket, start, acceptLoop are unchanged) ...
void Server::initSocket() {
    listen_sock_ = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock_ < 0) {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
    setsockopt(listen_sock_, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    addr.sin_addr.s_addr = (bind_ip_ == "0.0.0.0") ? INADDR_ANY : inet_addr(bind_ip_.c_str());

    if (bind(listen_sock_, (sockaddr*)&addr, sizeof(addr)) < 0) {
        throw std::runtime_error("Bind failed. Maybe the port is already in use.");
    }

    if (listen(listen_sock_, 10) < 0) {
        throw std::runtime_error("Listen failed");
    }

    std::cout << "Server listening on " << bind_ip_ << ":" << port_ << std::endl;
}

void Server::closeSocket() {
    if (listen_sock_ >= 0) {
#ifdef _WIN32
        closesocket(listen_sock_);
#else
        close(listen_sock_);
#endif
        listen_sock_ = -1;
    }
}

void Server::start() {
    acceptLoop();
}

void Server::acceptLoop() {
    while (true) {
        sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int client_sock = accept(listen_sock_, (sockaddr*)&clientAddr, &clientLen);
        if (client_sock < 0) {
            std::cerr << "Accept failed, continuing..." << std::endl;
            continue;
        }

        std::string client_ip = inet_ntoa(clientAddr.sin_addr);
        std::cout << "[" << Timestamp::nowUTC() << "] Connection from " << client_ip << std::endl;

        handleNewConnection(client_sock);
    }
}


std::string Server::recvLine(int sock) {
    std::string out;
    char buf[1024];

    while (true) {
        int r = recv(sock, buf, sizeof(buf)-1, 0);
        if (r <= 0) break;
        buf[r] = 0;
        out += buf;
        if (out.find('\n') != std::string::npos) break;
    }

    return StringUtils::trim(out);
}

void Server::sendLine(int sock, const std::string& line) {
    std::string msg = line + "\n";
    send(sock, msg.c_str(), (int)msg.size(), 0);
}

// --- THIS FUNCTION IS HEAVILY MODIFIED ---
void Server::handleNewConnection(int client_sock) {
    std::cout << "[" << Timestamp::nowUTC() << "] Waiting for command from client..." << std::endl;

    std::string line;

    // Keep waiting for a valid message or disconnection
    while (true) {
        line = recvLine(client_sock);

        if (line.empty()) {
            char tmp;
#ifdef _WIN32
            int result = recv(client_sock, &tmp, 1, MSG_PEEK);
#else
            int result = recv(client_sock, &tmp, 1, MSG_PEEK);
#endif
            if (result == 0) {
                std::cout << "Client disconnected gracefully." << std::endl;
                break;
            } else if (result < 0) {
                std::cout << "Connection closed or error occurred." << std::endl;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue;
        }

        std::cout << "[" << Timestamp::nowUTC() << "] Received command: " << line << std::endl;

        if (StringUtils::startsWith(line, "CREATE:")) {
            std::string chat_id = line.substr(strlen("CREATE:"));
            chat_id = StringUtils::trim(chat_id);

            if (active_chats_.count(chat_id) == 0) {
                auto room = std::make_shared<ChatRoom>(chat_id);
                active_chats_[chat_id] = room;
                room->addParticipant(client_sock, 'A');
                sendLine(client_sock, "INFO:Waiting for participant...");
                std::cout << "Chat " << chat_id << " created (A joined)" << std::endl;
                return;
            } else {
                sendLine(client_sock, "INFO:Chat ID already exists");
            }
            break;
        }
        else if (StringUtils::startsWith(line, "JOIN:")) {
            std::string chat_id = line.substr(strlen("JOIN:"));
            chat_id = StringUtils::trim(chat_id);

            if (active_chats_.count(chat_id) == 0) {
                sendLine(client_sock, "INFO:Chat not found");
            } else {
                auto room = active_chats_[chat_id];
                bool ok = room->addParticipant(client_sock, 'B');

                if (!ok) {
                    sendLine(client_sock, "INFO:Chat full");
                } else {
                    // --- START OF NEW HANDSHAKE ---
                    
                    // 1. Send "Join" ping to both clients
                    std::cout << "Chat " << chat_id << " ready. Pinging clients..." << std::endl;
                    room->notifyAll("CHATJOINED:" + chat_id);

                    // 2. Wait for ACK from Client A
                    int sock_A = room->getParticipantSocket('A');
                    std::cout << "Waiting for ACK from Client A..." << std::endl;
                    std::string ackA = recvLine(sock_A);
                    if (!StringUtils::startsWith(ackA, "ACK_JOIN:" + chat_id)) {
                        std::cerr << "Client A sent bad ACK: " << ackA << std::endl;
                        break; // Will close socket
                    }
                    std::cout << "Client A ACK received." << std::endl;

                    // 3. Wait for ACK from Client B (the current client)
                    std::cout << "Waiting for ACK from Client B..." << std::endl;
                    std::string ackB = recvLine(client_sock);
                     if (!StringUtils::startsWith(ackB, "ACK_JOIN:" + chat_id)) {
                        std::cerr << "Client B sent bad ACK: " << ackB << std::endl;
                        break; // Will close socket
                    }
                    std::cout << "Client B ACK received." << std::endl;

                    // 4. Both clients are ready. Send "Start" ping.
                    std::cout << "Both clients acknowledged. Starting chat." << std::endl;
                    room->notifyAll("CHAT_STARTED:" + chat_id);
                    
                    // --- END OF NEW HANDSHAKE ---

                    room->runLoop(); // blocking chat session
                    active_chats_.erase(chat_id);
                    std::cout << "Chat " << chat_id << " closed and removed." << std::endl;
                    return;
                }
            }
            break;
        }
        else {
            sendLine(client_sock, "INFO:Unknown command");
        }
    }

#ifdef _WIN32
    closesocket(client_sock);
#else
    close(client_sock);
#endif
}