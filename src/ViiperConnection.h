#ifndef VIIPERCONNECTION_H
#define VIIPERCONNECTION_H

#include <optional>
#include <string_view>
#include <viiper/client.hpp>
#include "VirtualController.h"

class ViiperConnection {
    public:
        //static ViiperConnection(std::string host, std::uint16_t port);
        ~ViiperConnection();
        ViiperConnection() = delete;
        static void Init(const std::string& address, int port);

        [[nodiscard]] static std::unique_ptr<VirtualController> CreateVirtualController(
            std::string controller_type);

    private:
        inline static std::optional<viiper::ViiperClient> client_;
        // std::string_view ip_addr_;
        inline static std::uint32_t bus_id_{};
        inline static viiper::Device device_info_{};
};
#endif