#include "DualShock4Controller.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <viiper/device.hpp>
#include <viiper/devices/dualshock4.hpp>
#include "PlayerState.h"
#include "VirtualController.h"

DualShock4Controller::DualShock4Controller(std::string type,
                                           std::unique_ptr<viiper::ViiperDevice> stream,
                                           std::size_t output_packet_size)
    : VirtualController(std::move(type), std::move(stream), output_packet_size) {}

DualShock4Controller::~DualShock4Controller() {
    stream_->stop();
}

std::int8_t DualShock4Controller::ScaleInt16ToInt8(std::int16_t val) {
    const auto shifted = static_cast<std::int32_t>(val) + 32768;
    return static_cast<std::int8_t>((shifted / 256) - 128);
}

std::int16_t DualShock4Controller::EncodeGyro(float radians_per_sec) {
    constexpr double counts_per_rad_per_sec = 16.0 * 180.0 / std::numbers::pi;
    const double counts = radians_per_sec * counts_per_rad_per_sec;
    return static_cast<std::int16_t>(std::lround(std::clamp(counts, -32768.0, 32767.0)));
}

std::int16_t DualShock4Controller::EncodeAccel(float meters_per_sec_squared) {
    const double counts = meters_per_sec_squared * 835.07;
    return static_cast<std::int16_t>(std::lround(std::clamp(counts, -32768.0, 32767.0)));
}

void DualShock4Controller::Send(const PlayerState& state) const {
    viiper::dualshock4::Input input{};

    FaceButtonState face_buttons = state.buttons.face;
    DPadState dpad = state.buttons.dpad;
    StickButtonState stick_buttons = state.buttons.sticks;
    BumperState bumpers = state.buttons.bumpers;
    UtilityState utility = state.buttons.utility;
    AxesState axis = state.axes;
    GyroState gyro = state.motion.gyro;
    AccelState accel = state.motion.accel;

    if (face_buttons.south) {
        input.buttons |= viiper::dualshock4::ButtonCross;
    }

    if (face_buttons.east) {
        input.buttons |= viiper::dualshock4::ButtonCircle;
    }

    if (face_buttons.west) {
        input.buttons |= viiper::dualshock4::ButtonSquare;
    }

    if (face_buttons.north) {
        input.buttons |= viiper::dualshock4::ButtonTriangle;
    }

    if (dpad.south) {
        input.dpad |= viiper::dualshock4::DPadDown;
    }

    if (dpad.east) {
        input.dpad |= viiper::dualshock4::DPadRight;
    }

    if (dpad.west) {
        input.dpad |= viiper::dualshock4::DPadLeft;
    }

    if (dpad.north) {
        input.dpad |= viiper::dualshock4::DPadUp;
    }

    if (stick_buttons.lstick) {
        input.buttons |= viiper::dualshock4::ButtonL3;
    }

    if (stick_buttons.rstick) {
        input.buttons |= viiper::dualshock4::ButtonR3;
    }

    if (bumpers.lb) {
        input.buttons |= viiper::dualshock4::ButtonL1;
    }

    if (bumpers.rb) {
        input.buttons |= viiper::dualshock4::ButtonR1;
    }

    if (bumpers.lsl || bumpers.rsl) {
        input.buttons |= viiper::dualshock4::ButtonL1;
    }

    if (bumpers.lsr || bumpers.rsr) {
        input.buttons |= viiper::dualshock4::ButtonR1;
    }

    if (utility.select) {
        input.buttons |= viiper::dualshock4::ButtonShare;
    }

    if (utility.start) {
        input.buttons |= viiper::dualshock4::ButtonOptions;
    }

    if (utility.home || utility.capture) {
        input.buttons |= viiper::dualshock4::ButtonPS;
    }

    input.sticklx = DualShock4Controller::ScaleInt16ToInt8(axis.leftx);
    input.stickly = DualShock4Controller::ScaleInt16ToInt8(axis.lefty);
    input.stickrx = DualShock4Controller::ScaleInt16ToInt8(axis.rightx);
    input.stickry = DualShock4Controller::ScaleInt16ToInt8(axis.righty);

    input.triggerl2 = axis.left_trigger;
    input.triggerr2 = axis.right_trigger;

    input.gyrox = EncodeGyro(gyro.gyrox);
    input.gyroy = EncodeGyro(gyro.gyroy);
    input.gyroz = EncodeGyro(gyro.gyroz);

    input.accelx = EncodeAccel(accel.accelx);
    input.accely = EncodeAccel(accel.accely);
    input.accelz = EncodeAccel(accel.accelz);

    stream_->send(input);
}

void DualShock4Controller::HandleOutputReport(std::span<const std::uint8_t> report) const {
    auto output = viiper::dualshock4::Output::from_bytes(report.data(), report.size());

    if (output.is_error()) {
        return;
    }

    const auto& output_val = output.value();

    if ((output_val.updateflags & viiper::dualshock4::UpdateFlagRumble) != 0U) {
        uint8_t large_motor = output_val.rumblelarge;
        uint8_t small_motor = output_val.rumblesmall;

        PushRumbleEvent(rumble_event_,
                        {.id = GetID(), .low_freq = large_motor, .high_freq = small_motor});
    }
}