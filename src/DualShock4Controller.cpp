#include "DualShock4Controller.h"
#include <viiper/devices/dualshock4.hpp>
#include "PlayerState.h"

DualShock4Controller::DualShock4Controller(std::string type,
                                           std::unique_ptr<viiper::ViiperDevice> stream)
    : VirtualController(std::move(type), std::move(stream)) {}

void DualShock4Controller::Send(const PlayerState& state) const {
    viiper::dualshock4::Input input{};

    FaceButtonState face_buttons = state.GetFaceButtonState();
    DPadState dpad = state.GetDpadState();
    StickButtonState stick_buttons = state.GetStickButtonState();
    BumperState bumpers = state.GetBumperState();
    UtilityState utility = state.GetUtilityState();
    AxisState axis = state.GetAxisState();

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

    stream_->send(input);
}