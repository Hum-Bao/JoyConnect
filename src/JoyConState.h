#ifndef JOYCONSTATE_H
#define JOYCONSTATE_H

#include <SDL3/SDL_events.h>
#include <array>
#include <optional>
#include "SDL3/SDL_gamepad.h"
#include "SDL3/SDL_stdinc.h"

class JoyConState {

    public:
        static constexpr int BUTTON_COUNT = 21;
        JoyConState() = default;

        void UpdateButtons(const SDL_GamepadButtonEvent& event);
        void UpdateAxes(const SDL_GamepadAxisEvent& event);
        void UpdateGyro(const SDL_GamepadSensorEvent& event);
        void UpdateAccel(const SDL_GamepadSensorEvent& event);
        [[nodiscard]] const std::array<bool, JoyConState::BUTTON_COUNT>& GetButtonState() const;
        [[nodiscard]] const std::array<int16_t, SDL_GAMEPAD_AXIS_COUNT>& GetAxesState() const;
        [[nodiscard]] const std::array<float, 3>& GetGyroState() const;
        [[nodiscard]] const std::array<float, 3>& GetAccelState() const;
        [[nodiscard]] bool HasCompleteMotionSample() const;

    private:
        std::array<bool, BUTTON_COUNT> buttons_;
        std::array<int16_t, SDL_GAMEPAD_AXIS_COUNT> axis_;
        std::array<float, 3> gyro_;
        std::array<float, 3> accel_;
        std::optional<uint64_t> gyro_timestamp_;
        std::optional<uint64_t> accel_timestamp_;
};
#endif