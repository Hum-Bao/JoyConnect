#include "PlayerSession.h"

#include <utility>
#include "JoyCon.h"
#include "JoyConManager.h"
#include "Mappings.h"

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

[[nodiscard]] std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>>
PlayerSession::GetJoystickIDs() const {
    return {left_, right_};
}

void PlayerSession::SendInput() const {
    PlayerState state = Mappings::Map(JoyConManager::GetJoyConState(left_),
                                      JoyConManager::GetJoyConState(right_), orientation_);
    output_controller_->Send(state);
}

[[nodiscard]] int PlayerSession::GetPlayerNum() const {
    return player_num_;
}

[[nodiscard]] std::optional<SDL_JoystickID> PlayerSession::GetMotionSource() const {
    if (output_controller_->GetType() != "dualshock4") {
        return std::nullopt;
    }
    return (right_ != std::nullopt) ? right_ : left_;
}

[[nodiscard]] bool PlayerSession::EnableGyro() const {
    SDL_JoystickID instance_id = GetMotionSource().value();
    if (instance_id == right_ && left_ != std::nullopt) {
        JoyConManager::DisableJoyConMotion(left_.value());
    }
    return JoyConManager::EnableJoyConMotion(instance_id);
}

[[nodiscard]] bool PlayerSession::DisableGyro() const {
    SDL_JoystickID instance_id = GetMotionSource().value();
    return JoyConManager::DisableJoyConMotion(instance_id);
}

[[nodiscard]] const std::unique_ptr<VirtualController>& PlayerSession::GetOutputController() const {
    return output_controller_;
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
