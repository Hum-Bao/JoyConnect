#ifndef DUALSHOCK4CONTROLLER_H
#define DUALSHOCK4CONTROLLER_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <viiper/device.hpp>
#include "PlayerState.h"
#include "VirtualController.h"

class DualShock4Controller : public VirtualController {
    public:
        ~DualShock4Controller() override;
        explicit DualShock4Controller(std::string type,
                                      std::unique_ptr<viiper::ViiperDevice> stream,
                                      std::size_t output_packet_size);
        void Send(const PlayerState& state) const override;

    private:
        static std::int8_t ScaleInt16ToInt8(std::int16_t val);
        static std::int16_t EncodeGyro(float radians_per_sec);
        static std::int16_t EncodeAccel(float meters_per_sec_squared);

    protected:
        void HandleOutputReport(std::span<const std::uint8_t> report) const override;
};
#endif