#ifndef MAPPINGS_H
#define MAPPINGS_H

#include <string_view>
#include "JoyConState.h"
#include "PlayerSession.h"
#include "PlayerState.h"
#include "SDL3/SDL_gamepad.h"

class Mappings {
    public:
        static std::string_view GetButtonLabelText(SDL_GamepadButton button);
        static std::string_view GetAxisLabelText(SDL_GamepadAxis axis);

        /*
        struct DS4Mapping {
                static bool send_state(SDL_Gamepad* gp, DS4DeviceState& state,
                                       DSDeviceHandle device) {
                    state.Buttons = 0;
                    if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH)) {
                        state.Buttons |= DS_BUTTON_CROSS;
                    }
                    if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_EAST)) {
                        state.Buttons |= DS_BUTTON_CIRCLE;
                    }
                    if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_WEST)) {
                        state.Buttons |= DS_BUTTON_SQUARE;
                    }
                    if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_NORTH)) {
                        state.Buttons |= DS_BUTTON_TRIANGLE;
                    }
                    return SetDS4DeviceState(device, state) != 0;
                }
        };
*/
        static PlayerState Map(const JoyConState* left, const JoyConState* right,
                               Orientation orientation);

        const static int DEADZONE_POS = 8000;
        const static int DEADZONE_NEG = -8000;

        const static int LEFTX_DEADZONE_POS = 8000;
        const static int LEFTX_DEADZONE_NEG = -8000;
        const static int LEFTY_DEADZONE = 8000;

        const static int RIGHTX_DEADZONE = 8000;
        const static int RIGHTY_DEADZONE = 8000;

    private:
        static PlayerState MapVertical(const JoyConState* left, const JoyConState* right);
        static PlayerState MapHorizontal(const JoyConState* left, const JoyConState* right);
        static Sint16 InvertAxis(Sint16 axis_val);
};
#endif