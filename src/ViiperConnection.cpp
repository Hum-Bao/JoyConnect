#include "ViiperConnection.h"
#include <SDL3/SDL_events.h>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <viiper/client.hpp>
#include <viiper/devices/dualshock4.hpp>
#include <viiper/devices/xbox360.hpp>
#include "DualShock4Controller.h"
#include "VirtualController.h"
#include "Xbox360Controller.h"

ViiperConnection::~ViiperConnection() {
    client_->busdeviceremove(device_info_.busid, device_info_.devid);
}

bool ViiperConnection::Init(const std::string& address, std::uint16_t port,
                            const std::string& password) {
    client_.emplace(address, port, password);

    while (true) {
        auto bus_list = client_->buslist();
        if (!bus_list.is_error()) {
            if (bus_list.value().buses.empty()) {
                auto create_result = client_->buscreate(std::nullopt);
                if (create_result.is_error()) {
                    std::cerr << "BusCreate error: " << create_result.error().to_string() << "\n";
                    return false;
                }
                bus_id_ = create_result.value().busid;
            } else {
                bus_id_ = bus_list.value().buses[0];
            }
            std::cout << "Connected to VIIPER server\n";
            return true;
        }

        const auto expected = "connection failed: " + address + ":" + std::to_string(port);
        if (bus_list.error().to_string() != expected) {
            std::cerr << "BusList error: " << bus_list.error().to_string() << "\n";
            return false;
        }

        std::cout << "Failed to connect to VIIPER server. Retrying in 5 seconds\n";

        // Sleep 5s in 100ms chunks so "quit" from CommandListener exits promptly
        for (int i = 0; i < 50; ++i) {
            SDL_Event quit_event{};
            if (SDL_PeepEvents(&quit_event, 1, SDL_GETEVENT, SDL_EVENT_QUIT, SDL_EVENT_QUIT) > 0) {
                return false;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

[[nodiscard]] std::unique_ptr<VirtualController> ViiperConnection::CreateVirtualController(
    std::string controller_type) {
    auto device_result = client_->busdeviceadd(bus_id_, {.type = controller_type});
    if (device_result.is_error()) {
        std::cerr << "AddDevice error: " << device_result.error().to_string() << "\n";
        return nullptr;
    }
    device_info_ = std::move(device_result.value());

    auto stream_result = client_->connectDevice(device_info_.busid, device_info_.devid);
    if (stream_result.is_error()) {
        std::cerr << "Connect error: " << stream_result.error().to_string() << "\n";
        return nullptr;
    }

    std::cout << "Connected to device " << device_info_.devid << " on bus " << device_info_.busid
              << "\n";

    std::unique_ptr<VirtualController> controller;

    if (controller_type == "xbox360") {
        controller = std::make_unique<Xbox360Controller>(
            controller_type, std::move(stream_result.value()), viiper::xbox360::OUTPUT_SIZE);
    } else if (controller_type == "dualshock4") {
        controller = std::make_unique<DualShock4Controller>(
            controller_type, std::move(stream_result.value()), viiper::dualshock4::OUTPUT_SIZE);
    } else {
        std::cout << "Invalid controller type provided " << controller_type << "\n";
        return nullptr;
    }
    controller->ListenForOutput();

    return controller;
}
