#include "config_loader.h"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

nlohmann::json ConfigLoader::load(const std::string& path) {
    std::ifstream ifs(path);
    if (!ifs) {
        // return default config if file missing
        json fallback;
        fallback["bind_ip"] = "0.0.0.0";
        fallback["port"] = 8080;
        std::cout << "Config file not found, using defaults." << std::endl;
        return fallback;
    }
    json j;
    ifs >> j;
    return j;
}
