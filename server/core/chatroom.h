#pragma once

#include <string>
#include <vector>
#include "message.h"
#include "logger.h"

class ChatRoom {
public:
    ChatRoom(const std::string& id);
    bool addParticipant(int sock, char id);
    void runLoop();
    void notifyAll(const std::string& msg);
    
    // --- THIS IS THE NEW FUNCTION WE ADDED ---
    // It gets the socket for 'A' or 'B'
    int getParticipantSocket(char id) const;

private:
    std::string chat_id_;
    int participant_A_;
    int participant_B_;
    int client_count_;
    Logger logger_;

    // Private helper functions
    void sendLine(int sock, const std::string& line);
    std::string recvLine(int sock);
    void closeAll();
};