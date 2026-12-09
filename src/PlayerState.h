#ifndef PLAYERSTATE_H
#define PLAYERSTATE_H

#include <stdint.h>
#include <viiper/devices/dualshock4.hpp>
#include <viiper/devices/xbox360.hpp>
#include "SDL3/SDL_stdinc.h"

struct FaceButtonState {
        bool south = false;
        bool east = false;
        bool west = false;
        bool north = false;
};

struct DPadState {
        bool south = false;
        bool east = false;
        bool west = false;
        bool north = false;
};

struct BumperState {
        bool rb = false;
        bool lb = false;
        bool rsl = false;
        bool rsr = false;
        bool lsl = false;
        bool lsr = false;
};

struct StickButtonState {
        bool lstick = false;
        bool rstick = false;
};

struct UtilityState {
        bool select = false;
        bool start = false;
        bool capture = false;
        bool home = false;
};

struct AxisState {
        Sint16 leftx = 0;
        Sint16 lefty = 0;
        Sint16 rightx = 0;
        Sint16 righty = 0;
        uint8_t left_trigger = 0;
        uint8_t right_trigger = 0;
};

class PlayerState {
    public:
        PlayerState(const FaceButtonState& face_buttons, const DPadState& dpad,
                    const BumperState& bumpers, const StickButtonState& stick_buttons,
                    const UtilityState& utility, const AxisState& axis);
        void SetFaceButtons(const FaceButtonState& state);
        void SetDPad(const DPadState& state);
        void SetBumperState(const BumperState& state);
        void SetStickButtonState(const StickButtonState& state);
        void SetUtilityState(const UtilityState& state);
        void SetAxisState(const AxisState& state);

        [[nodiscard]] FaceButtonState GetFaceButtonState() const;
        [[nodiscard]] DPadState GetDpadState() const;
        [[nodiscard]] BumperState GetBumperState() const;
        [[nodiscard]] StickButtonState GetStickButtonState() const;
        [[nodiscard]] UtilityState GetUtilityState() const;
        [[nodiscard]] AxisState GetAxisState() const;

    private:
        FaceButtonState face_buttons_;
        DPadState dpad_;
        BumperState bumpers_;
        StickButtonState stick_buttons_;
        UtilityState utility_;
        AxisState axis_;
};
#endif