#ifndef DUALSHOCK4CONTROLLER_H
#define DUALSHOCK4CONTROLLER_H

#include "VirtualController.h"

class DualShock4Controller : public VirtualController {
    public:
        explicit DualShock4Controller(std::string type,
                                      std::unique_ptr<viiper::ViiperDevice> stream);
        void Send(const PlayerState& state) const override;

    private:
        static Sint8 ScaleInt16ToInt8(Sint16 val) {
            const auto shifted = static_cast<std::int32_t>(val) + 32768;
            return static_cast<Sint8>((shifted / 256) - 128);
        }
};
#endif