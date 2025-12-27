#include "logger.h"
#include "../utils/file_manager.h"
#include "../utils/timestamp.h"
#include "../includes/nlohmann/json.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>

using json = nlohmann::json;

Logger::Logger(const std::string& chat_id)
    : chat_id_(chat_id) {
    ensureChatsFolderExists();
}

Logger::~Logger() {
    // ensure final save (optional)
    save();
}

void Logger::ensureChatsFolderExists() {
    FileManager::ensureFolder("chats");
}

void Logger::appendMessage(const std::string& sender, const std::string& text) {
    Message m;
    m.sender = sender;
    m.text = text;
    m.timestamp = Timestamp::nowUTC();
    messages_.push_back(m);
}

void Logger::save() {
    json j;
    j["chat_id"] = chat_id_;
    j["messages"] = json::array();
    for (const auto& m : messages_) {
        json entry;
        entry["sender"] = m.sender;
        entry["text"] = m.text;
        entry["timestamp"] = m.timestamp;
        j["messages"].push_back(entry);
    }

    std::string fname = "chats/chat_" + chat_id_ + ".json";
    std::ofstream ofs(fname, std::ios::trunc);
    if (!ofs) {
        std::cerr << "Logger: failed to open file " << fname << std::endl;
        return;
    }
    ofs << j.dump(2);
    ofs.close();
}
