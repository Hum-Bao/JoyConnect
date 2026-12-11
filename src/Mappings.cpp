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

PlayerState Mappings::MapVertical(const JoyConState* left, const JoyConState* right) {
    constexpr std::array<bool, JoyConState::BUTTON_COUNT> no_buttons{};
    const auto& left_buttons = (left != nullptr) ? left->GetButtonState() : no_buttons;
    const auto& right_buttons = (right != nullptr) ? right->GetButtonState() : no_buttons;

    FaceButtonState face_state;
    DPadState dpad_state;
    BumperState bumper_state;
    StickButtonState stick_button_state;
    UtilityState utility_state;
    AxisState axis_state;
    GyroState gyro_state;
    AccelState accel_state;

    for (int count = 0; count < no_buttons.size(); ++count) {
        if (!left_buttons[count] && !right_buttons[count]) {
            continue;
        }

        switch (static_cast<SDL_GamepadButton>(count)) {
            // Face buttons
            case SDL_GAMEPAD_BUTTON_SOUTH: {
                face_state.south = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_EAST: {
                face_state.east = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_WEST: {
                face_state.west = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_NORTH: {
                face_state.north = true;
                break;
            }

            // Start/Select/Home/Capture
            case SDL_GAMEPAD_BUTTON_BACK: {
                utility_state.select = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_GUIDE: {
                utility_state.home = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_START: {
                utility_state.start = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_MISC1: {
                utility_state.capture = true;
                break;
            }

            // Sticks
            case SDL_GAMEPAD_BUTTON_LEFT_STICK: {
                stick_button_state.lstick = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_STICK: {
                stick_button_state.rstick = true;
                break;
            }

            // Bumpers
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: {
                bumper_state.lb = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: {
                bumper_state.rb = true;
                break;
            }

            // D-pad
            case SDL_GAMEPAD_BUTTON_DPAD_UP: {
                dpad_state.north = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: {
                dpad_state.south = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: {
                dpad_state.west = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: {
                dpad_state.east = true;
                break;
            }

            //RSR/LSR/RSL/LSL
            case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: {
                bumper_state.rsr = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: {
                bumper_state.lsl = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: {
                bumper_state.rsl = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: {
                bumper_state.lsr = true;
                break;
            }
        }
    }

    constexpr std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT> neutral_axes{};
    const auto& left_axes = (left != nullptr) ? left->GetAxisState() : neutral_axes;
    const auto& right_axes = (right != nullptr) ? right->GetAxisState() : neutral_axes;

    for (size_t count = 0; count < neutral_axes.size(); ++count) {
        const auto axis = static_cast<SDL_GamepadAxis>(count);
        const bool is_right = (axis == SDL_GAMEPAD_AXIS_RIGHTX || axis == SDL_GAMEPAD_AXIS_RIGHTY ||
                               axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
        const Sint16 raw_val = is_right ? right_axes[count] : left_axes[count];
        const Sint16 corrected_val =
            (raw_val >= DEADZONE_NEG && raw_val <= DEADZONE_POS) ? 0 : raw_val;
        switch (axis) {
            case SDL_GAMEPAD_AXIS_LEFTX: {
                axis_state.leftx = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_LEFTY: {
                axis_state.lefty = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHTX: {
                axis_state.rightx = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHTY: {
                axis_state.righty = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: {
                axis_state.left_trigger = (corrected_val > 0) ? 255 : 0;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: {
                axis_state.right_trigger = (corrected_val > 0) ? 255 : 0;
                break;
            }
        }
    }

    const auto& motion_source = (right == nullptr) ? left : right;
    const auto& gyro_arr = motion_source->GetGyroState();
    const auto& accel_arr = motion_source->GetAccelState();

    gyro_state.gyrox = gyro_arr[0];
    gyro_state.gyroy = gyro_arr[1];
    gyro_state.gyroz = gyro_arr[2];

    accel_state.accelx = accel_arr[0];
    accel_state.accely = accel_arr[1];
    accel_state.accelz = accel_arr[2];

    return {face_state,    dpad_state, bumper_state, stick_button_state,
            utility_state, axis_state, gyro_state,   accel_state};
}

PlayerState Mappings::MapHorizontal(const JoyConState* left, const JoyConState* right) {
    constexpr std::array<bool, JoyConState::BUTTON_COUNT> no_buttons{};
    const auto& left_buttons = (left != nullptr) ? left->GetButtonState() : no_buttons;
    const auto& right_buttons = (right != nullptr) ? right->GetButtonState() : no_buttons;

    FaceButtonState face_state;
    DPadState dpad_state;
    BumperState bumper_state;
    StickButtonState stick_button_state;
    UtilityState utility_state;
    AxisState axis_state;
    GyroState gyro_state;
    AccelState accel_state;

    for (int count = 0; count < no_buttons.size(); ++count) {
        if (!left_buttons[count] && !right_buttons[count]) {
            continue;
        }

        switch (static_cast<SDL_GamepadButton>(count)) {
            // Face buttons
            case SDL_GAMEPAD_BUTTON_SOUTH: {
                face_state.west = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_EAST: {
                face_state.south = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_WEST: {
                face_state.north = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_NORTH: {
                face_state.east = true;
                break;
            }

            // Start/Select/Home/Capture
            case SDL_GAMEPAD_BUTTON_BACK: {
                utility_state.select = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_GUIDE: {
                utility_state.home = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_START: {
                utility_state.start = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_MISC1: {
                utility_state.capture = true;
                break;
            }

            // Sticks
            case SDL_GAMEPAD_BUTTON_LEFT_STICK: {
                stick_button_state.lstick = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_STICK: {
                stick_button_state.rstick = true;
                break;
            }

            // Bumpers
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: {
                bumper_state.lb = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: {
                bumper_state.rb = true;
                break;
            }

            // D-pad
            case SDL_GAMEPAD_BUTTON_DPAD_UP: {
                dpad_state.west = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: {
                dpad_state.east = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: {
                dpad_state.south = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: {
                dpad_state.north = true;
                break;
            }

            //RSR/LSR/RSL/LSL
            case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: {
                bumper_state.rsr = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: {
                bumper_state.lsl = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: {
                bumper_state.rsl = true;
                break;
            }
            case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: {
                bumper_state.lsr = true;
                break;
            }
        }
    }

    constexpr std::array<Sint16, SDL_GAMEPAD_AXIS_COUNT> neutral_axes{};
    const auto& left_axes = (left != nullptr) ? left->GetAxisState() : neutral_axes;
    const auto& right_axes = (right != nullptr) ? right->GetAxisState() : neutral_axes;

    for (size_t count = 0; count < neutral_axes.size(); ++count) {
        const auto axis = static_cast<SDL_GamepadAxis>(count);
        const bool is_right = (axis == SDL_GAMEPAD_AXIS_RIGHTX || axis == SDL_GAMEPAD_AXIS_RIGHTY ||
                               axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
        const Sint16 raw_val = is_right ? right_axes[count] : left_axes[count];
        const Sint16 corrected_val =
            (raw_val >= DEADZONE_NEG && raw_val <= DEADZONE_POS) ? 0 : raw_val;
        switch (axis) {
            case SDL_GAMEPAD_AXIS_LEFTX: {
                axis_state.lefty = InvertAxis(corrected_val);
                break;
            }
            case SDL_GAMEPAD_AXIS_LEFTY: {
                axis_state.leftx = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHTX: {
                //axis_state.righty = corrected_val;
                axis_state.righty = corrected_val;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHTY: {
                axis_state.rightx = InvertAxis(corrected_val);
            }
            case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: {
                axis_state.left_trigger = (corrected_val > 0) ? 255 : 0;
                break;
            }
            case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: {
                axis_state.right_trigger = (corrected_val > 0) ? 255 : 0;
                break;
            }
        }
    }
    const auto& motion_source = (right == nullptr) ? left : right;
    const auto& gyro_arr = motion_source->GetGyroState();
    const auto& accel_arr = motion_source->GetAccelState();

    gyro_state.gyrox = gyro_arr[0];
    gyro_state.gyroy = gyro_arr[1];
    gyro_state.gyroz = gyro_arr[2];

    accel_state.accelx = accel_arr[0];
    accel_state.accely = accel_arr[1];
    accel_state.accelz = accel_arr[2];

    return {face_state,    dpad_state, bumper_state, stick_button_state,
            utility_state, axis_state, gyro_state,   accel_state};
}

PlayerState Mappings::Map(const JoyConState* left, const JoyConState* right,
                          Orientation orientation) {

    if (orientation == Orientation::JOYCON_VERTICAL) {
        return MapVertical(left, right);
    }

    return MapHorizontal(left, right);
}
