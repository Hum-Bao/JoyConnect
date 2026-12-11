#ifndef JOYCON_H
#define JOYCON_H

#include <SDL3/SDL_gamepad.h>
#include <memory>
#include "JoyConState.h"
#include "SDL3/SDL_events.h"

class JoyCon {

    public:
        explicit JoyCon(SDL_JoystickID instance_id);
        ~JoyCon();

        JoyCon(const JoyCon&) = delete;
        JoyCon& operator=(const JoyCon&) = delete;

        void UpdateButtonState(const SDL_GamepadButtonEvent& event);
        void UpdateAxisState(const SDL_GamepadAxisEvent& event);
        void UpdateGyroState(const SDL_GamepadSensorEvent& event);
        void UpdateAccelState(const SDL_GamepadSensorEvent& event);

        [[nodiscard]] const JoyConState& GetState() const;

        [[nodiscard]] SDL_Gamepad* GetGamepadID() const;

    private:
        SDL_JoystickID instance_id_;
        std::unique_ptr<SDL_Gamepad, decltype(&SDL_CloseGamepad)> gamepad_id_;
        bool is_right_;
        JoyConState state_;
};

#endif
