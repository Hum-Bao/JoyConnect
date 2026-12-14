#include "JoyConManager.h"
#include <iostream>
#include <unordered_map>
#include "JoyCon.h"
#include "SDL3/SDL_gamepad.h"
#include "SDL3/SDL_joystick.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_sensor.h"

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
    // Disable rumble on destruction as rumble continues indefintely unless it is sent an update by the game
    RumbleJoyCon(instance_id, 0, 0);
    JoyConManager::joycon_map.erase(instance_id);
}

void JoyConManager::UpdateJoyConButtonState(const SDL_GamepadButtonEvent& event) {
    const auto it = joycon_map.find(event.which);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be found\n";
        return;
    }
    it->second.UpdateButtonState(event);
}

void JoyConManager::UpdateJoyConAxesState(SDL_JoystickID instance_id,
                                          const SDL_GamepadAxisEvent& event) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be found\n";
        return;
    }
    it->second.UpdateAxesState(event);
}

void JoyConManager::UpdateJoyConGyroState(SDL_JoystickID instance_id,
                                          const SDL_GamepadSensorEvent& event) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be "
                     "found\n";
        return;
    }
    it->second.UpdateGyroState(event);
}

void JoyConManager::UpdateJoyConAccelState(SDL_JoystickID instance_id,
                                           const SDL_GamepadSensorEvent& event) {
    const auto it = joycon_map.find(instance_id);
    if (it == joycon_map.end()) {
        std::cout << "Can't update Joy-Con as it cannot be "
                     "found\n";
        return;
    }
    it->second.UpdateAccelState(event);
}

SDL_Gamepad* JoyConManager::GetJoyConSDL_Gamepad(SDL_JoystickID instance_id) {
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

bool JoyConManager::EnableJoyConMotion(SDL_JoystickID instance_id) {
    SDL_Gamepad* gamepad_id = GetJoyConSDL_Gamepad(instance_id);
    if (!SDL_GamepadHasSensor(gamepad_id, SDL_SENSOR_GYRO)) {
        std::cerr << "JoyCon reports no gyro sensor\n";
        return false;
    }
    if (!SDL_SetGamepadSensorEnabled(gamepad_id, SDL_SENSOR_GYRO, true)) {
        std::cerr << "Error enabling gyro sensor\n";
        return false;
    }

    if (!SDL_GamepadHasSensor(gamepad_id, SDL_SENSOR_ACCEL)) {
        std::cerr << "JoyCon reports no accel sensor\n";
        return false;
    }
    if (!SDL_SetGamepadSensorEnabled(gamepad_id, SDL_SENSOR_ACCEL, true)) {
        std::cerr << "Error enabling accel sensor\n";
        return false;
    }

    return true;
}

void JoyConManager::RumbleJoyCon(SDL_JoystickID instance_id, uint16_t low_freq,
                                 uint16_t high_freq) {
    SDL_Gamepad* gamepad = GetJoyConSDL_Gamepad(instance_id);

    if (gamepad == nullptr) {
        return;
    }

    if (!SDL_RumbleGamepad(gamepad, low_freq, high_freq, 0)) {
        SDL_Log("Rumble failed: %s", SDL_GetError());
    }
}

bool JoyConManager::DisableJoyConMotion(SDL_JoystickID instance_id) {
    SDL_Gamepad* gamepad_id = GetJoyConSDL_Gamepad(instance_id);
    if (!SDL_GamepadHasSensor(gamepad_id, SDL_SENSOR_GYRO)) {
        std::cerr << "JoyCon reports no gyro sensor\n";
        return false;
    }
    if (!SDL_SetGamepadSensorEnabled(gamepad_id, SDL_SENSOR_GYRO, false)) {
        std::cerr << "Error disabling gyro sensor\n";
        return false;
    }

    if (!SDL_GamepadHasSensor(gamepad_id, SDL_SENSOR_ACCEL)) {
        std::cerr << "JoyCon reports no accel sensor\n";
        return false;
    }
    if (!SDL_SetGamepadSensorEnabled(gamepad_id, SDL_SENSOR_ACCEL, false)) {
        std::cerr << "Error disabling accel sensor\n";
        return false;
    }
    return true;
}