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

        static ButtonState MapButtons(const JoyConState* left, const JoyConState* right,
                                      const Orientation& orientation);

        static AxesState MapAxes(const JoyConState* left, const JoyConState* right,
                                 const Orientation& orientation);

        static MotionState MapMotion(const JoyConState& source);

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
        static bool IsButtonDown(const JoyConState* left, const JoyConState* right,
                                 SDL_GamepadButton button);

        static PlayerState MapVertical(const JoyConState* left, const JoyConState* right);
        static PlayerState MapHorizontal(const JoyConState* left, const JoyConState* right);

        static ButtonState MapButtonsVertical(const JoyConState* left, const JoyConState* right);
        static ButtonState MapButtonsHorizontal(const JoyConState* left, const JoyConState* right);

        static int16_t ApplyDeadzone(int16_t val);
        static AxesState MapAxesVertical(const JoyConState* left, const JoyConState* right);
        static AxesState MapAxesHorizontal(const JoyConState* left, const JoyConState* right);
        static Sint16 InvertAxis(Sint16 axis_val);
};
#endif