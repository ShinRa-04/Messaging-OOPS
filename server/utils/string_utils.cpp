#include "string_utils.h"
#include <algorithm>
#include <sstream>

namespace StringUtils {

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool startsWith(const std::string& s, const std::string& prefix) {
    if (s.size() < prefix.size()) return false;
    return std::equal(prefix.begin(), prefix.end(), s.begin());
}

std::vector<std::string> split(const std::string& s, char delim, int maxParts) {
    std::vector<std::string> out;
    std::istringstream iss(s);
    std::string token;
    while (std::getline(iss, token, delim)) {
        out.push_back(token);
        if (maxParts > 0 && (int)out.size() >= maxParts) {
            std::string rest;
            std::getline(iss, rest);
            if (!rest.empty()) out.back() += std::string(1, delim) + rest;
            break;
        }
    }
    return out;
}

} // namespace StringUtils
