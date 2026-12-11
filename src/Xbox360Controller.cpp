#include "Xbox360Controller.h"
#include <utility>
#include <viiper/devices/xbox360.hpp>
#include "PlayerState.h"
#include "VirtualController.h"

Xbox360Controller::Xbox360Controller(std::string type, std::unique_ptr<viiper::ViiperDevice> stream)
    : VirtualController(std::move(type), std::move(stream)) {}

Sint16 Xbox360Controller::InvertAxis(Sint16 axis_val) {
    return (axis_val == SDL_MIN_SINT16 ? SDL_MAX_SINT16 : static_cast<Sint16>(-axis_val));
}

void Xbox360Controller::Send(const PlayerState& state) const {
    viiper::xbox360::Input input{};

    FaceButtonState face_buttons = state.GetFaceButtonState();
    DPadState dpad = state.GetDpadState();
    StickButtonState stick_buttons = state.GetStickButtonState();
    BumperState bumpers = state.GetBumperState();
    UtilityState utility = state.GetUtilityState();
    AxisState axis = state.GetAxisState();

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