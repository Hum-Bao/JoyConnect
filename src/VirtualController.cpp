#include "VirtualController.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <viiper/device.hpp>
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"

VirtualController::VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream,
                                     std::size_t output_packet_size)
    : type_(std::move(type)), stream_(std::move(stream)), output_packet_size_(output_packet_size) {}

void VirtualController::OutputCallback(const std::uint8_t* data, std::size_t size) {
    if (data == nullptr || size == 0 || output_packet_size_ == 0) {
        return;
    }

    buffer_.insert(buffer_.end(), data, data + size);

    std::size_t offset = 0;
    while (buffer_.size() - offset >= output_packet_size_) {
        HandleOutputReport(std::span{buffer_.data() + offset, output_packet_size_});
        offset += output_packet_size_;
    }

    if (offset > 0) {
        buffer_.erase(buffer_.begin(), buffer_.begin() + static_cast<std::ptrdiff_t>(offset));
    }
}

void VirtualController::ListenForOutput() {
    if (output_packet_size_ == 0) {
        std::cerr << "Invalid packet size of 0 set for controller\n";
        return;
    }

    buffer_.clear();
    buffer_.reserve(output_packet_size_ * 2);

    stream_->on_output(output_packet_size_,
                       std::bind_front(&VirtualController::OutputCallback, this));
}

void VirtualController::SetEventCodes(uint32_t output_event, uint32_t rumble_event) {
    output_event_ = output_event;
    rumble_event_ = rumble_event;
}

bool VirtualController::PushRumbleEvent(std::uint32_t rumble_event_code, RumbleEvent rumble_event) {
    auto payload = std::make_unique<RumbleEvent>(rumble_event);

    SDL_Event event{};
    event.type = rumble_event_code;
    event.user.data1 = payload.release();

    if (!SDL_PushEvent(&event)) {
        std::cerr << "Could not queue " << event.type << " command: " << SDL_GetError() << "\n";
        delete static_cast<RumbleEvent*>(event.user.data1);
        return false;
    }
    return true;
}

[[nodiscard]] std::uint8_t VirtualController::GetID() const {
    return id_;
}

[[nodiscard]] const std::string& VirtualController::GetType() const {
    return type_;
}