#include "chatroom.h"
#include <iostream>
#include <stdexcept>
#include <cstring>
#include "utils/timestamp.h"

#ifdef _WIN32
  #include <winsock2.h>
#else
  #include <unistd.h>
  #define closesocket close
#endif



ChatRoom::ChatRoom(const std::string& id)
    : chat_id_(id), participant_A_(-1), participant_B_(-1), client_count_(0), logger_(id) {
    std::cout << "ChatRoom " << id << " created." << std::endl;
}

bool ChatRoom::addParticipant(int sock, char id) {
    if (client_count_ >= 2) return false;

    if (id == 'A' && participant_A_ == -1) {
        participant_A_ = sock;
        client_count_++;
        return true;
    }
    if (id == 'B' && participant_B_ == -1) {
        participant_B_ = sock;
        client_count_++;
        return true;
    }
    return false;
}

int ChatRoom::getParticipantSocket(char id) const {
    if (id == 'A') return participant_A_;
    if (id == 'B') return participant_B_;
    return -1;
}

void ChatRoom::notifyAll(const std::string& msg) {
    if (participant_A_ != -1) sendLine(participant_A_, msg);
    if (participant_B_ != -1) sendLine(participant_B_, msg);
}

void ChatRoom::closeAll() {
    if (participant_A_ != -1) closesocket(participant_A_);
    if (participant_B_ != -1) closesocket(participant_B_);
    std::cout << "ChatRoom " << chat_id_ << " closed." << std::endl;
}

void ChatRoom::runLoop() {
    std::cout << "Chat " << chat_id_ << " is starting." << std::endl;
    
    // --- FIX 2: Use .appendMessage() ---
    logger_.appendMessage("SYSTEM", "Chat session started.");
    // --- END OF FIX 2 ---

    int active_sock = participant_A_;
    int idle_sock = participant_B_;

    try {
        while (true) {
            std::string line = recvLine(active_sock);
            if (line.empty()) {
                notifyAll("INFO:Participant disconnected.");
                break;
            }

            // Check for our simple "MSG:" protocol
            if (line.rfind("MSG:", 0) == 0) {
                // Get text after "MSG:"
                std::string text = line.substr(4);
                
                char sender = (active_sock == participant_A_) ? 'A' : 'B';
                
                // --- FIX 3: Use .appendMessage() ---
                logger_.appendMessage(std::string(1, sender), text);
                // --- END OF FIX 3 ---

                std::cout << "[" << chat_id_ << "] " << sender << ": " << text << std::endl;
                
                // Forward to idle client
                // We send "MSG:sender:text"
                // The client.cpp onReadyRead splits by ':'
                sendLine(idle_sock, "MSG:" + std::string(1, sender) + ":" + text);
            }
            
            // Swap turns
            std::swap(active_sock, idle_sock);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error in chat " << chat_id_ << ": " << e.what() << std::endl;
        notifyAll("INFO:Chat error, disconnecting.");
    }
    
    logger_.save();
    closeAll();
}

std::string ChatRoom::recvLine(int sock) {
    std::string out;
    char buf[1024];

    while (true) {
        int r = recv(sock, buf, sizeof(buf)-1, 0);
        if (r <= 0) {
            // Treat 0 (graceful close) and < 0 (error) as a disconnect
            throw std::runtime_error("Client disconnected or recv error");
        }
        buf[r] = 0;
        out += buf;
        // Stop reading when we have a full line
        if (out.find('\n') != std::string::npos) break;
    }
    
    size_t newline = out.find('\n');
    if (newline != std::string::npos) {
        // Return just the line, without the newline
        return out.substr(0, newline);
    }
    return out; // Should be rare, but return what we have
}

void ChatRoom::sendLine(int sock, const std::string& line) {
    std::string msg = line + "\n";
    send(sock, msg.c_str(), (int)msg.size(), 0);
}