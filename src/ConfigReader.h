#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <fstream>

class ConfigReader {
    public:
        static bool Init();
        static bool ConfigExists();

        static std::pair<std::string, int> ReadViiperConfig();

    private:
        static inline std::ifstream config_file_;
};
#endif