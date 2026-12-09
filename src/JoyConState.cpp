#include "JoyConState.h"
#include <string>
#include "SDL3/SDL_gamepad.h"

/*
JoyConState::JoyConState() {
    buttons_ = {};
    buttons_.fill(false);
}*/

void JoyConState::UpdateButtons(const SDL_GamepadButtonEvent& event) {
    buttons_[event.button] = event.down;
}

void JoyConState::UpdateAxis(const SDL_GamepadAxisEvent& event) {
    axis_[event.axis] = event.value;
}

const std::array<bool, JoyConState::BUTTON_COUNT>& JoyConState::GetButtonState() const {
    return buttons_;
}

const std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT>& JoyConState::GetAxisState() const {
    return axis_;
}

std::string test_func(SDL_GamepadButton button) {
    switch (button) {
        // Face buttons
        case SDL_GAMEPAD_BUTTON_EAST: {
            return "A";
        }
        case SDL_GAMEPAD_BUTTON_SOUTH: {
            return "B";
        }
        case SDL_GAMEPAD_BUTTON_WEST: {
            return "Y";
        }
        case SDL_GAMEPAD_BUTTON_NORTH: {
            return "X";
        }

        // D-pad
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: {
            return "D-pad Right";
        }
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: {
            return "D-pad Down";
        }
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: {
            return "D-pad Left";
        }
        case SDL_GAMEPAD_BUTTON_DPAD_UP: {
            return "D-pad Up";
        }
        default: {
            return "Unknown/not a face button";
        }

        // /Bumper/SL/SR
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: {
            return "RB";
        }
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: {
            return "LB";
        }
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: {
            return "RSL";
        }
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: {
            return "RSR";
        }
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: {
            return "LSR";
        }
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: {
            return "LSL";
        }

        // Sticks
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK: {
            return "R";
        }
        case SDL_GAMEPAD_BUTTON_LEFT_STICK: {
            return "L";
        }

        // Start/Select/Home/Capture
        case SDL_GAMEPAD_BUTTON_START: {
            return "Start";
        }
        case SDL_GAMEPAD_BUTTON_BACK: {
            return "Select";
        }
        case SDL_GAMEPAD_BUTTON_GUIDE: {
            return "Home";
        }
        case SDL_GAMEPAD_BUTTON_MISC1: {
            return "Capture";
        }
    }
}

std::string GetAxisLabelText(SDL_GamepadAxis axis) {

    switch (axis) {
        // Triggers
        case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: {
            return "Right Trigger";
        }
        case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: {
            return "Left Trigger";
        }

        // Sticks
        case SDL_GAMEPAD_AXIS_LEFTX:
        case SDL_GAMEPAD_AXIS_LEFTY: {
            return "Left Stick";
        }

        case SDL_GAMEPAD_AXIS_RIGHTX:
        case SDL_GAMEPAD_AXIS_RIGHTY: {
            return "Right Stick";
        }

        default: {
            return "Unknown Axis";
        }
    }
}