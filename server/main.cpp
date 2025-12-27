#include <iostream>
#include <string>
#include "core/server.h"
#include "utils/config_loader.h"

int main(int argc, char** argv) {
    // Default config path
    std::string config_path = "configs/server_config.json";
    if (argc > 1) config_path = argv[1];

    try {
        auto cfg = ConfigLoader::load(config_path);
        std::string bind_ip = cfg.value("bind_ip", "0.0.0.0");
        int port = cfg.value("port", 8080);

        Server server(bind_ip, port);
        std::cout << "Starting server on " << bind_ip << ":" << port << std::endl;
        server.start(); // blocking, runs until terminated
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
