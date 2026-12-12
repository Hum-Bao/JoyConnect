#include "JoyCon.h"
#include <SDL3/SDL_gamepad.h>
#include <iostream>
#include "SDL3/SDL_joystick.h"

JoyCon::JoyCon(SDL_JoystickID instance_id)
    : instance_id_(instance_id),
      gamepad_id_(SDL_OpenGamepad(instance_id), &SDL_CloseGamepad),
      is_right_(SDL_GetGamepadType(gamepad_id_.get()) ==
                SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT),
      state_() {
    std::cout << "Created JoyCon with name: " << SDL_GetJoystickNameForID(instance_id) << "\n";
}

JoyCon::~JoyCon() {
    std::cout << "Destroyed JoyCon with name: " << SDL_GetJoystickNameForID(instance_id_) << "\n";
    //SDL_CloseGamepad(gamepad_id_.get());
}

SDL_Gamepad* JoyCon::GetGamepadID() const {
    return gamepad_id_.get();
}

void JoyCon::UpdateButtonState(const SDL_GamepadButtonEvent& event) {
    state_.UpdateButtons(event);
}

void JoyCon::UpdateAxesState(const SDL_GamepadAxisEvent& event) {
    state_.UpdateAxes(event);
}

void JoyCon::UpdateGyroState(const SDL_GamepadSensorEvent& event) {
    state_.UpdateGyro(event);
}

void JoyCon::UpdateAccelState(const SDL_GamepadSensorEvent& event) {
    state_.UpdateAccel(event);
}

const JoyConState& JoyCon::GetState() const {
    return state_;
}