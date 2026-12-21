#ifndef VIIPERCONNECTION_H
#define VIIPERCONNECTION_H

#include <cstdint>
#include <optional>
#include <viiper/client.hpp>
#include "VirtualController.h"


class ViiperConnection {
    public:
        //static ViiperConnection(std::string host, std::uint16_t port);
        ~ViiperConnection();
        ViiperConnection() = delete;
        static bool Init(const std::string& address, std::uint16_t port,
                         const std::string& password);

        [[nodiscard]] static std::unique_ptr<VirtualController> CreateVirtualController(
            std::string controller_type);

    private:
        inline static std::optional<viiper::ViiperClient> client_;
        inline static std::uint32_t bus_id_{};
        inline static viiper::Device device_info_{};
};
#endif