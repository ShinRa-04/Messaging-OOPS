#pragma once
#include <string>
#include <vector>
#include "message.h"

class Logger {
public:
    explicit Logger(const std::string& chat_id);
    ~Logger();

    void appendMessage(const std::string& sender, const std::string& text);
    void save(); // write to ./chats/chat_<id>.json

private:
    std::string chat_id_;
    std::vector<Message> messages_;
    void ensureChatsFolderExists();
};
