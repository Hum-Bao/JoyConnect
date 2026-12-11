#ifndef JOYCONSTATE_H
#define JOYCONSTATE_H

#include <SDL3/SDL_events.h>
#include <array>
#include "SDL3/SDL_gamepad.h"
#include "SDL3/SDL_stdinc.h"

class JoyConState {

    public:
        static constexpr int BUTTON_COUNT = 21;
        JoyConState() = default;

        void UpdateButtons(const SDL_GamepadButtonEvent& event);
        void UpdateAxis(const SDL_GamepadAxisEvent& event);
        void UpdateGyro(const SDL_GamepadSensorEvent& event);
        void UpdateAccel(const SDL_GamepadSensorEvent& event);
        [[nodiscard]] const std::array<bool, JoyConState::BUTTON_COUNT>& GetButtonState() const;
        [[nodiscard]] const std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT>& GetAxisState() const;
        [[nodiscard]] const std::array<float, 3>& GetGyroState() const;
        [[nodiscard]] const std::array<float, 3>& GetAccelState() const;

    private:
        //std::array<bool, SDL_GAMEPAD_BUTTON_COUNT> buttons_;
        std::array<bool, BUTTON_COUNT> buttons_;
        std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT> axis_;
        std::array<float, 3> gyro_;
        std::array<float, 3> accel_;
};
#endif