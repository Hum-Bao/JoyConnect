#ifndef JOYCONMANAGER_H
#define JOYCONMANAGER_H

#include <SDL3/SDL_gamepad.h>
#include <optional>
#include <unordered_map>
#include "JoyCon.h"
#include "SDL3/SDL_joystick.h"

//TODO: Ensure only JoyCons are added - kbricks

class JoyConManager {
    public:
        static void InitFactory();
        static bool CreateJoyCon(SDL_JoystickID instance_id);
        static void DestroyJoyCon(SDL_JoystickID instance_id);
        static SDL_Gamepad* GetJoyConSDL_Gamepad(const SDL_JoystickID& instance_id);
        static void UpdateJoyConButtonState(SDL_JoystickID instance_id,
                                            const SDL_GamepadButtonEvent& event);
        static void UpdateJoyConAxisState(SDL_JoystickID instance_id,
                                          const SDL_GamepadAxisEvent& event);

        static const JoyConState* GetJoyConState(std::optional<SDL_JoystickID> instance_id);

    private:
        inline static std::unordered_map<SDL_JoystickID, JoyCon> joycon_map =
            std::unordered_map<SDL_JoystickID, JoyCon>();
        inline static int last_player_index = 0;
};
#endif