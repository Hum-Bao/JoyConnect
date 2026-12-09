#include "PlayerState.h"

PlayerState::PlayerState(const FaceButtonState& face_buttons, const DPadState& dpad,
                         const BumperState& bumpers, const StickButtonState& stick_buttons,
                         const UtilityState& utility, const AxisState& axis)
    : face_buttons_(face_buttons),
      dpad_(dpad),
      bumpers_(bumpers),
      stick_buttons_(stick_buttons),
      utility_(utility),
      axis_(axis) {}

void PlayerState::SetFaceButtons(const FaceButtonState& state) {
    face_buttons_ = state;
}

void PlayerState::SetDPad(const DPadState& state) {
    dpad_ = state;
}

void PlayerState::SetBumperState(const BumperState& state) {
    bumpers_ = state;
}

void PlayerState::SetStickButtonState(const StickButtonState& state) {
    stick_buttons_ = state;
}

void PlayerState::SetUtilityState(const UtilityState& state) {
    utility_ = state;
}

[[nodiscard]] FaceButtonState PlayerState::GetFaceButtonState() const {
    return face_buttons_;
}

[[nodiscard]] DPadState PlayerState::GetDpadState() const {
    return dpad_;
}

[[nodiscard]] BumperState PlayerState::GetBumperState() const {
    return bumpers_;
}

[[nodiscard]] StickButtonState PlayerState::GetStickButtonState() const {
    return stick_buttons_;
}

[[nodiscard]] UtilityState PlayerState::GetUtilityState() const {
    return utility_;
}

[[nodiscard]] AxisState PlayerState::GetAxisState() const {
    return axis_;
}