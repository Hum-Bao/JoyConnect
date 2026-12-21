#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <cstdint>
#include <fstream>
#include <string>

class ConfigReader {
    public:
        struct ViiperConfig {
                std::string host;
                std::uint16_t port = 0;
                std::string password;
        };

        static bool Init();

        static bool ConfigExists();

        static ViiperConfig ReadViiperConfig();

    private:
        static inline std::ifstream config_file_;
};
#endif