#include "file_manager.h"
#include <filesystem>
#include <iostream>

void FileManager::ensureFolder(const std::string& folder) {
    std::filesystem::path p(folder);
    if (!std::filesystem::exists(p)) {
        try {
            std::filesystem::create_directories(p);
        } catch (const std::exception& ex) {
            std::cerr << "Failed to create folder " << folder << ": " << ex.what() << std::endl;
        }
    }
}
