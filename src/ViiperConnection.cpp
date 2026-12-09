#include "ViiperConnection.h"
#include <iostream>
#include <viiper/client.hpp>
#include "DualShock4Controller.h"
#include "Xbox360Controller.h"

ViiperConnection::~ViiperConnection() {
    client_->busdeviceremove(device_info_.busid, device_info_.devid);
}

void ViiperConnection::Init(const std::string& address) {
    client_.emplace(address, 3242);

    auto bus_list = client_->buslist();
    if (bus_list.is_error()) {
        std::cerr << "BusList error: " << bus_list.error().to_string() << "\n";
        return;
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

    if (controller_type == "xbox360") {
        return std::make_unique<Xbox360Controller>(controller_type,
                                                   std::move(stream_result.value()));
    }
    if (controller_type == "dualshock4") {
        return std::make_unique<DualShock4Controller>(controller_type,
                                                      std::move(stream_result.value()));
    }

    std::cout << "Invalid controller type provided " << controller_type << "\n";
    return nullptr;
}
