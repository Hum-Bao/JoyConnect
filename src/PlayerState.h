#ifndef PLAYERSTATE_H
#define PLAYERSTATE_H

#include <cstdint>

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

struct AxesState {
        int16_t leftx = 0;
        int16_t lefty = 0;
        int16_t rightx = 0;
        int16_t righty = 0;
        uint8_t left_trigger = 0;
        uint8_t right_trigger = 0;
};

struct ButtonState {
        FaceButtonState face{};
        DPadState dpad{};
        BumperState bumpers{};
        StickButtonState sticks{};
        UtilityState utility{};
};

struct GyroState {
        float gyrox = 0.0F;
        float gyroy = 0.0F;
        float gyroz = 0.0F;
};

struct AccelState {
        float accelx = 0.0F;
        float accely = 0.0F;
        float accelz = 0.0F;
};

struct MotionState {
        GyroState gyro{};
        AccelState accel{};
};

struct PlayerState {
        ButtonState buttons{};
        AxesState axes{};
        MotionState motion{};
};
#endif