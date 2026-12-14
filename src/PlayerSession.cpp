#include "PlayerSession.h"
#include <utility>
#include "JoyConManager.h"
#include "Mappings.h"
#include "SDL3/SDL_joystick.h"

PlayerSession::PlayerSession(std::optional<SDL_JoystickID> left,
                             std::optional<SDL_JoystickID> right, Orientation orientation,
                             std::unique_ptr<VirtualController> output_controller, int player_num)
    : left_(left),
      right_(right),
      orientation_(orientation),
      output_controller_(std::move(output_controller)),
      player_num_(player_num) {}

[[nodiscard]] bool PlayerSession::UsesJoyCon(SDL_JoystickID id) const {
    return left_ == id || right_ == id;
}

[[nodiscard]] bool PlayerSession::UsesVirtualController(uint8_t id) const {
    return output_controller_->GetID() == id;
}

[[nodiscard]] std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>>
PlayerSession::GetJoystickIDs() const {
    return {left_, right_};
}

void PlayerSession::UpdateButtons() {
    const auto* left = JoyConManager::GetJoyConState(left_);
    const auto* right = JoyConManager::GetJoyConState(right_);

    player_state_.buttons = Mappings::MapButtons(left, right, orientation_);
    SendInput();
}

void PlayerSession::UpdateAxes() {
    const auto* left = JoyConManager::GetJoyConState(left_);
    const auto* right = JoyConManager::GetJoyConState(right_);

    player_state_.axes = Mappings::MapAxes(left, right, orientation_);
    SendInput();
}

void PlayerSession::UpdateMotion(const JoyConState& source) {
    player_state_.motion = Mappings::MapMotion(source);
    SendInput();
}

void PlayerSession::SendInput() const {
    output_controller_->Send(player_state_);
}

void PlayerSession::RefreshState() {
    const auto* left = JoyConManager::GetJoyConState(left_);
    const auto* right = JoyConManager::GetJoyConState(right_);

    player_state_.buttons = Mappings::MapButtons(left, right, orientation_);

    player_state_.axes = Mappings::MapAxes(left, right, orientation_);

    SendInput();
}

[[nodiscard]] int PlayerSession::GetPlayerNum() const {
    return player_num_;
}

[[nodiscard]] std::optional<SDL_JoystickID> PlayerSession::GetMotionSource() const {
    if (output_controller_->GetType() == "xbox360") {
        return std::nullopt;
    }
    return (right_ != std::nullopt) ? right_ : left_;
}

[[nodiscard]] bool PlayerSession::EnableGyro() const {
    const auto source = GetMotionSource();

    if (source == std::nullopt) {
        return false;
    }

    if (source == right_ && left_ != std::nullopt) {

        JoyConManager::DisableJoyConMotion(*left_);
    }

    return JoyConManager::EnableJoyConMotion(*source);
}

[[nodiscard]] bool PlayerSession::DisableGyro() const {
    const auto source = GetMotionSource();

    if (source == std::nullopt) {
        return false;
    }

    return JoyConManager::DisableJoyConMotion(*source);
}

[[nodiscard]] const std::unique_ptr<VirtualController>& PlayerSession::GetOutputController() const {
    return output_controller_;
}

void PlayerSession::SetRumble(uint8_t low_freq, uint8_t high_freq) {
    const uint16_t low = low_freq * 257;
    const uint16_t high = high_freq * 257;

    if (left_ && right_) {
        JoyConManager::RumbleJoyCon(*left_, low, 0);
        JoyConManager::RumbleJoyCon(*right_, 0, high);
    } else if (left_) {
        JoyConManager::RumbleJoyCon(*left_, low, high);
    } else if (right_) {
        JoyConManager::RumbleJoyCon(*right_, low, high);
    }
}

[[nodiscard]] Orientation PlayerSession::GetOrientation() const {
    return orientation_;
}

void PlayerSession::RotateOrientation() {
    orientation_ = (orientation_ == Orientation::JOYCON_HORIZONTAL)
                       ? orientation_ = Orientation::JOYCON_VERTICAL
                       : orientation_ = Orientation::JOYCON_HORIZONTAL;
}

void PlayerSession::SetOrientation(Orientation orientation) {
    orientation_ = orientation;
}

void PlayerSession::SetLeftJoystickID(std::optional<SDL_JoystickID> instance_id) {
    left_ = instance_id;
}

void PlayerSession::SetRightJoystickID(std::optional<SDL_JoystickID> instance_id) {
    right_ = instance_id;
}
