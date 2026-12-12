#include "JoyConState.h"
#include "SDL3/SDL_gamepad.h"

void JoyConState::UpdateButtons(const SDL_GamepadButtonEvent& event) {
    buttons_[event.button] = event.down;
}

void JoyConState::UpdateAxes(const SDL_GamepadAxisEvent& event) {
    axis_[event.axis] = event.value;
}

void JoyConState::UpdateGyro(const SDL_GamepadSensorEvent& event) {
    for (int count = 0; count < 3; ++count) {
        gyro_[count] = event.data[count];
    }
    gyro_timestamp_ = event.sensor_timestamp;
}

void JoyConState::UpdateAccel(const SDL_GamepadSensorEvent& event) {
    for (int count = 0; count < 3; ++count) {
        accel_[count] = event.data[count];
    }
    accel_timestamp_ = event.sensor_timestamp;
}

[[nodiscard]] const std::array<bool, JoyConState::BUTTON_COUNT>& JoyConState::GetButtonState()
    const {
    return buttons_;
}

[[nodiscard]] const std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT>& JoyConState::GetAxesState() const {
    return axis_;
}

[[nodiscard]] const std::array<float, 3>& JoyConState::GetGyroState() const {
    return gyro_;
}

[[nodiscard]] const std::array<float, 3>& JoyConState::GetAccelState() const {
    return accel_;
}

[[nodiscard]] bool JoyConState::HasCompleteMotionSample() const {
    return gyro_timestamp_.has_value() && gyro_timestamp_ == accel_timestamp_;
}