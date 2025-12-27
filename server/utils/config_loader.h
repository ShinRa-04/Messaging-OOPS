#pragma once
#include <string>
#include <map>
#include <nlohmann/json.hpp>

class ConfigLoader {
public:
    // Returns parsed JSON object map-like (simple wrapper)
    static nlohmann::json load(const std::string& path);
};
