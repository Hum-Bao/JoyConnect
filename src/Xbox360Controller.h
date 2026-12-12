#ifndef XBOX360CONTROLLER_H
#define XBOX360CONTROLLER_H

#include "VirtualController.h"

class Xbox360Controller : public VirtualController {
    public:
        explicit Xbox360Controller(std::string type, std::unique_ptr<viiper::ViiperDevice> stream);
        void Send(const PlayerState& state) const override;

    private:
        static int16_t InvertAxis(int16_t axis_val);
};
#endif