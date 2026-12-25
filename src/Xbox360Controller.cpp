#include "Xbox360Controller.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <viiper/device.hpp>
#include <viiper/devices/xbox360.hpp>
#include "PlayerState.h"
#include "VirtualController.h"

Xbox360Controller::Xbox360Controller(std::string type, std::unique_ptr<viiper::ViiperDevice> stream,
                                     std::size_t output_packet_size)
    : VirtualController(std::move(type), std::move(stream), output_packet_size) {}

int16_t Xbox360Controller::InvertAxis(int16_t axis_val) {
    return (axis_val == std::numeric_limits<int16_t>::min() ? std::numeric_limits<int16_t>::max()
                                                            : static_cast<int16_t>(-axis_val));
}

Xbox360Controller::~Xbox360Controller() {
    stream_->stop();
}

void Xbox360Controller::Send(const PlayerState& state) const {
    viiper::xbox360::Input input{};

    FaceButtonState face_buttons = state.buttons.face;
    DPadState dpad = state.buttons.dpad;
    StickButtonState stick_buttons = state.buttons.sticks;
    BumperState bumpers = state.buttons.bumpers;
    UtilityState utility = state.buttons.utility;
    AxesState axis = state.axes;

    if (face_buttons.south) {
        input.buttons |= viiper::xbox360::ButtonA;
    }

    if (face_buttons.east) {
        input.buttons |= viiper::xbox360::ButtonB;
    }

    if (face_buttons.west) {
        input.buttons |= viiper::xbox360::ButtonX;
    }

    if (face_buttons.north) {
        input.buttons |= viiper::xbox360::ButtonY;
    }

    if (dpad.south) {
        input.buttons |= viiper::xbox360::ButtonDPadDown;
    }

    if (dpad.east) {
        input.buttons |= viiper::xbox360::ButtonDPadRight;
    }

    if (dpad.west) {
        input.buttons |= viiper::xbox360::ButtonDPadLeft;
    }

    if (dpad.north) {
        input.buttons |= viiper::xbox360::ButtonDPadUp;
    }

    if (stick_buttons.lstick) {
        input.buttons |= viiper::xbox360::ButtonLThumb;
    }

    if (stick_buttons.rstick) {
        input.buttons |= viiper::xbox360::ButtonRThumb;
    }

    if (bumpers.lb) {
        input.buttons |= viiper::xbox360::ButtonLShoulder;
    }

    if (bumpers.rb) {
        input.buttons |= viiper::xbox360::ButtonRShoulder;
    }

    if (bumpers.lsl || bumpers.rsl) {
        input.buttons |= viiper::xbox360::ButtonLShoulder;
    }

    if (bumpers.lsr || bumpers.rsr) {
        input.buttons |= viiper::xbox360::ButtonRShoulder;
    }

    if (utility.select) {
        input.buttons |= viiper::xbox360::ButtonBack;
    }

    if (utility.start) {
        input.buttons |= viiper::xbox360::ButtonStart;
    }

    if (utility.home || utility.capture) {
        input.buttons |= viiper::xbox360::ButtonGuide;
    }

    input.lx = axis.leftx;
    input.ly = InvertAxis(axis.lefty);

    input.rx = axis.rightx;
    input.ry = InvertAxis(axis.righty);

    input.lt = axis.left_trigger;
    input.rt = axis.right_trigger;

    stream_->send(input);
}

void Xbox360Controller::HandleOutputReport(std::span<const std::uint8_t> report) const {
    auto output = viiper::xbox360::Output::from_bytes(report.data(), report.size());

    if (output.is_error()) {
        return;
    }

    PushRumbleEvent(rumble_event_,
                    {.id = GetID(), .low_freq = output->left, .high_freq = output->right});
}