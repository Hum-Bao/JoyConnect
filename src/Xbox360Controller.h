#ifndef XBOX360CONTROLLER_H
#define XBOX360CONTROLLER_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <viiper/device.hpp>
#include "PlayerState.h"
#include "VirtualController.h"

class Xbox360Controller : public VirtualController {
    public:
        ~Xbox360Controller() override;
        explicit Xbox360Controller(std::string type, std::unique_ptr<viiper::ViiperDevice> stream,
                                   std::size_t output_packet_size);
        void Send(const PlayerState& state) const override;

    private:
        static int16_t InvertAxis(int16_t axis_val);

    protected:
        void HandleOutputReport(std::span<const std::uint8_t> report) const override;
};
#endif