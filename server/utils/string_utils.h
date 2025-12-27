#pragma once
#include <string>
#include <vector>

namespace StringUtils {
    std::string trim(const std::string& s);
    bool startsWith(const std::string& s, const std::string& prefix);
    std::vector<std::string> split(const std::string& s, char delim, int maxParts = -1);
}
