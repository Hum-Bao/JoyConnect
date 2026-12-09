#include "JoyConManager.h"
#include <iostream>
#include <unordered_map>
#include "JoyCon.h"
#include "SDL3/SDL_gamepad.h"
#include "SDL3/SDL_joystick.h"

bool JoyConManager::CreateJoyCon(SDL_JoystickID instance_id) {

    auto joycon = JoyConManager::joycon_map.try_emplace(instance_id, instance_id);

    if (!joycon.second) {
        return false;
    }

    SDL_Gamepad* temp_gamepad_ptr = joycon.first->second.GetGamepadID();

    /*
    int player_index = SDL_GetGamepadPlayerIndex(temp_gamepad_ptr);
    if (player_index == -1) {
        player_index = last_player_index + 1;
        ++last_player_index;
    }*/
    if (!SDL_SetGamepadPlayerIndex(temp_gamepad_ptr, last_player_index)) {
        std::cout << "Error setting player index\n";
    }
    ++last_player_index;

    return true;
}

void JoyConManager::DestroyJoyCon(SDL_JoystickID instance_id) {

    JoyConManager::joycon_map.erase(instance_id);
}

void JoyConManager::UpdateJoyConButtonState(SDL_JoystickID instance_id,
                                            const SDL_GamepadButtonEvent& event) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be found\n";
        return;
    }
    it->second.UpdateButtonState(event);
}

void JoyConManager::UpdateJoyConAxisState(SDL_JoystickID instance_id,
                                          const SDL_GamepadAxisEvent& event) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be found\n";
        return;
    }
    it->second.UpdateAxisState(event);
}

SDL_Gamepad* JoyConManager::GetJoyConSDL_Gamepad(const SDL_JoystickID& instance_id) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        return nullptr;
    }
    return it->second.GetGamepadID();
}

const JoyConState* JoyConManager::GetJoyConState(std::optional<SDL_JoystickID> instance_id) {
    if (!instance_id) {
        return nullptr;
    }

    const auto it = joycon_map.find(*instance_id);
    if (it == joycon_map.end()) {
        return nullptr;
    }
    return &it->second.GetState();
}