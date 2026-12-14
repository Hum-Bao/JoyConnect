#include "VirtualController.h"
#include <iostream>
#include "SDL3/SDL_events.h"

VirtualController::VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream)
    : type_(std::move(type)), stream_(std::move(stream)) {}

void VirtualController::ListenForOutput(std::size_t output_packet_size) {
    stream_->on_output(output_packet_size,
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