#ifndef DUALSHOCK4CONTROLLER_H
#define DUALSHOCK4CONTROLLER_H

#include "VirtualController.h"

class DualShock4Controller : public VirtualController {
    public:
        explicit DualShock4Controller(std::string type,
                                      std::unique_ptr<viiper::ViiperDevice> stream);
        void Send(const PlayerState& state) const override;

    private:
        static std::int8_t ScaleInt16ToInt8(std::int16_t val);
        static std::int16_t EncodeGyro(float radians_per_sec);
        static std::int16_t EncodeAccel(float meters_per_second_squared);
};
#endif