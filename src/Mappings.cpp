#include "mappings.h"
#include "JoyConState.h"
#include "PlayerSession.h"
#include "PlayerState.h"
#include "SDL3/SDL_gamepad.h"

std::string_view Mappings::GetButtonLabelText(SDL_GamepadButton button) {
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

std::string_view Mappings::GetAxisLabelText(SDL_GamepadAxis axis) {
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

Sint16 Mappings::InvertAxis(Sint16 axis_val) {
    return (axis_val == SDL_MIN_SINT16 ? SDL_MAX_SINT16 : static_cast<Sint16>(-axis_val));
}

bool Mappings::IsButtonDown(const JoyConState* left, const JoyConState* right,
                            SDL_GamepadButton button) {
    return ((left != nullptr) && left->GetButtonState()[button]) ||
           ((right != nullptr) && right->GetButtonState()[button]);
}

ButtonState Mappings::MapButtonsVertical(const JoyConState* left, const JoyConState* right) {
    ButtonState state{};

    // Face buttons
    state.face.south = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_SOUTH);
    state.face.east = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_EAST);
    state.face.west = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_WEST);
    state.face.north = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_NORTH);

    // Start/Select/Home/Capture
    state.utility.select = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_BACK);
    state.utility.home = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_GUIDE);
    state.utility.start = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_START);
    state.utility.capture = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_MISC1);

    // Sticks
    state.sticks.lstick = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_STICK);
    state.sticks.rstick = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_STICK);

    // Bumpers
    state.bumpers.lb = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    state.bumpers.rb = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);

    // D-pad
    state.dpad.north = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_UP);
    state.dpad.south = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    state.dpad.west = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    state.dpad.east = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_RIGHT);

    //RSR/LSR/RSL/LSL
    state.bumpers.rsr = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1);
    state.bumpers.lsl = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_PADDLE1);
    state.bumpers.rsl = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2);
    state.bumpers.lsr = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_PADDLE2);

    return state;
}

ButtonState Mappings::MapButtonsHorizontal(const JoyConState* left, const JoyConState* right) {
    ButtonState state{};

    // Face buttons
    state.face.west = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_SOUTH);
    state.face.south = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_EAST);
    state.face.north = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_WEST);
    state.face.east = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_NORTH);

    // Start/Select/Home/Capture
    state.utility.select = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_BACK);
    state.utility.home = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_GUIDE);
    state.utility.start = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_START);
    state.utility.capture = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_MISC1);

    // Sticks
    state.sticks.lstick = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_STICK);
    state.sticks.rstick = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_STICK);

    // Bumpers
    state.bumpers.lb = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    state.bumpers.rb = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);

    // D-pad
    state.dpad.west = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_UP);
    state.dpad.east = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    state.dpad.south = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    state.dpad.north = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_DPAD_RIGHT);

    //RSR/LSR/RSL/LSL
    state.bumpers.rsr = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1);
    state.bumpers.lsl = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_PADDLE1);
    state.bumpers.rsl = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2);
    state.bumpers.lsr = IsButtonDown(left, right, SDL_GAMEPAD_BUTTON_LEFT_PADDLE2);

    return state;
}

ButtonState Mappings::MapButtons(const JoyConState* left, const JoyConState* right,
                                 const Orientation& orientation) {
    if (orientation == Orientation::JOYCON_VERTICAL) {
        return MapButtonsVertical(left, right);
    }
    return MapButtonsHorizontal(left, right);
}

int16_t Mappings::ApplyDeadzone(int16_t val) {
    return (val >= DEADZONE_NEG && val <= DEADZONE_POS) ? 0 : val;
}

AxesState Mappings::MapAxesVertical(const JoyConState* left, const JoyConState* right) {
    AxesState axes{};

    if (left != nullptr) {
        const auto& raw_val = left->GetAxesState();
        axes.leftx = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_LEFTX]);
        axes.lefty = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_LEFTY]);
        axes.left_trigger = raw_val[SDL_GAMEPAD_AXIS_LEFT_TRIGGER] > DEADZONE_POS ? 255 : 0;
    }

    if (right != nullptr) {
        const auto& raw_val = right->GetAxesState();
        axes.rightx = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_RIGHTX]);
        axes.righty = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_RIGHTY]);
        axes.right_trigger = raw_val[SDL_GAMEPAD_AXIS_RIGHT_TRIGGER] > DEADZONE_POS ? 255 : 0;
    }

    return axes;
}

AxesState Mappings::MapAxesHorizontal(const JoyConState* left, const JoyConState* right) {
    AxesState axes{};

    if (left != nullptr) {
        const auto& raw_val = left->GetAxesState();
        axes.leftx = InvertAxis(ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_LEFTX]));
        axes.lefty = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_LEFTY]);
        axes.left_trigger = raw_val[SDL_GAMEPAD_AXIS_LEFT_TRIGGER] > DEADZONE_POS ? 255 : 0;
    }

    if (right != nullptr) {
        const auto& raw_val = right->GetAxesState();
        axes.rightx = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_RIGHTX]);
        axes.righty = ApplyDeadzone(raw_val[SDL_GAMEPAD_AXIS_RIGHTY]);
        axes.right_trigger = raw_val[SDL_GAMEPAD_AXIS_RIGHT_TRIGGER] > DEADZONE_POS ? 255 : 0;
    }

    return axes;
}

AxesState Mappings::MapAxes(const JoyConState* left, const JoyConState* right,
                            const Orientation& orientation) {
    if (orientation == Orientation::JOYCON_VERTICAL) {
        return MapAxesVertical(left, right);
    }
    return MapAxesHorizontal(left, right);
}

MotionState Mappings::MapMotion(const JoyConState& source) {
    const auto& gyro = source.GetGyroState();
    const auto& accel = source.GetAccelState();

    return {
        .gyro = {.gyrox = gyro[0], .gyroy = gyro[1], .gyroz = gyro[2]},
        .accel = {.accelx = accel[0], .accely = accel[1], .accelz = accel[2]},
    };
}

PlayerState Mappings::MapVertical(const JoyConState* left, const JoyConState* right) {}

PlayerState Mappings::MapHorizontal(const JoyConState* left, const JoyConState* right) {}

PlayerState Mappings::Map(const JoyConState* left, const JoyConState* right,
                          Orientation orientation) {

    if (orientation == Orientation::JOYCON_VERTICAL) {
        return MapVertical(left, right);
    }

    return MapHorizontal(left, right);
}
