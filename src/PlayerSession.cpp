#include "PlayerSession.h"

#include <utility>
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

[[nodiscard]] const std::unique_ptr<VirtualController>& PlayerSession::GetOutputController() const {
    return output_controller_;
}
