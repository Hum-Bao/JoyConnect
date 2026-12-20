#include "ConfigReader.h"
#include <fstream>
#include <iostream>
#include <utility>
#include "nlohmann/json.hpp"

using nlohmann::json;

bool ConfigReader::Init() {
    std::ifstream file("config.json");
    if (!file.is_open()) {
        std::cerr << "No config file exists in the root directory\n";
        return false;
    }
    config_file_ = std::move(file);
    return true;
}

std::pair<std::string, int> ConfigReader::ReadViiperConfig() {
    try {
        if (!config_file_.is_open()) {
            return {"", -1};
        }
        json config = json::parse(config_file_);
        if (config.contains("viiper") && config["viiper"].contains("host") &&
            config["viiper"].contains("port")) {
            std::string host = config["viiper"]["host"].get<std::string>();
            int port = config["viiper"]["port"].get<int>();
            return {host, port};
        } else {
            std::cerr << "Valid keys not found in config.json file\n";
        }
    } catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << '\n';
        config_file_.clear();
        config_file_.seekg(0);
    }
    return {"", -1};
}