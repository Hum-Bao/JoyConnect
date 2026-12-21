#include "ConfigReader.h"
#include <cstdint>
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

ConfigReader::ViiperConfig ConfigReader::ReadViiperConfig() {
    try {
        if (!config_file_.is_open()) {
            return {};
        }

        config_file_.clear();
        config_file_.seekg(0);

        json config = json::parse(config_file_);
        if (!config.is_object() || !config.contains("viiper") || !config["viiper"].is_object()) {
            std::cerr << "Valid 'viiper' object not found in config.json file\n";
            return {};
        }

        const auto& viiper = config["viiper"];
        if (!viiper.contains("host") || !viiper.contains("port")) {
            std::cerr << "Valid keys not found in config.json file\n";
            return {};
        }

        std::string password;
        if (viiper.contains("password")) {
            if (!viiper["password"].is_string()) {
                std::cerr << "Invalid type for 'viiper.password' in config.json file\n";
            } else {
                password = viiper["password"].get<std::string>();
            }
        }

        const auto& host = viiper["host"];
        const auto& port = viiper["port"];
        if (!host.is_string() || !port.is_number_integer()) {
            std::cerr << "Invalid types for 'viiper.host' or 'viiper.port' in config.json file\n";
            return {};
        }

        int port_val = port.get<int>();
        if (port_val < 1 || port_val > 65535) {
            std::cerr << "Supplied port number is out of acceptable range\n";
            return {};
        }

        return {
            .host = host.get<std::string>(),
            .port = static_cast<std::uint16_t>(port_val),
            .password = std::move(password),
        };
    } catch (const json::exception& e) {
        std::cerr << "JSON error: " << e.what() << '\n';
        config_file_.clear();
        config_file_.seekg(0);
    }
    return {};
}