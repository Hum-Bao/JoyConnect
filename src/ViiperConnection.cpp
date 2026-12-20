#include "ViiperConnection.h"
#include <iostream>
#include <thread>
#include <viiper/client.hpp>
#include <viiper/devices/dualshock4.hpp>
#include <viiper/devices/xbox360.hpp>
#include "DualShock4Controller.h"
#include "Xbox360Controller.h"

ViiperConnection::~ViiperConnection() {
    client_->busdeviceremove(device_info_.busid, device_info_.devid);
}

void ViiperConnection::Init(const std::string& address, int port) {
    client_.emplace(address, port);

    auto bus_list = client_->buslist();
    if (bus_list.is_error()) {
        if (bus_list.error().to_string() ==
            ("connection failed: " + address + ":" + std::to_string(port))) {
            while (true) {
                std::cout << "Failed to connect to VIIPER server. Retrying in 5 seconds\n";
                bus_list = client_->buslist();
                if (!bus_list.is_error()) {
                    break;
                }
                std::this_thread::sleep_for(std::chrono::seconds(5));
            }

        } else {
            std::cerr << "BusList error: " << bus_list.error().to_string() << "\n";
            return;
        }
    }

    if (bus_list.value().buses.empty()) {
        auto create_result = client_->buscreate(std::nullopt);
        if (create_result.is_error()) {
            std::cerr << "BusCreate error: " << create_result.error().to_string() << "\n";
            return;
        }
        bus_id_ = create_result.value().busid;
    } else {
        bus_id_ = bus_list.value().buses[0];
    }
    std::cout << "Connected to VIIPER server\n";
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
    int packet_size = 0;

    if (controller_type == "xbox360") {
        controller =
            std::make_unique<Xbox360Controller>(controller_type, std::move(stream_result.value()));
        packet_size = viiper::xbox360::OUTPUT_SIZE;
    } else if (controller_type == "dualshock4") {
        controller = std::make_unique<DualShock4Controller>(controller_type,
                                                            std::move(stream_result.value()));
        packet_size = viiper::dualshock4::OUTPUT_SIZE;
    } else {
        std::cout << "Invalid controller type provided " << controller_type << "\n";
        return nullptr;
    }
    controller->ListenForOutput(packet_size);

    return controller;
}
