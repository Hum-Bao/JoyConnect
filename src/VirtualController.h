#ifndef VIRTUALCONTROLLER_H
#define VIRTUALCONTROLLER_H

#include <cstdint>
#include <memory>
#include <string>
#include <viiper/device.hpp>
#include "PlayerState.h"

//TODO: Make VirtualController input persistent as well - Hum-Bao
//TODO: Add handling for TCP fragmentation - Hum-Bao

class VirtualController {
    public:
        struct RumbleEvent {
                uint8_t id;
                uint8_t low_freq;
                uint8_t high_freq;
        };

        virtual ~VirtualController() = default;
        explicit VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream);

        virtual void Send(const PlayerState& state) const = 0;

        void ListenForOutput(std::size_t output_packet_size);

        static bool PushRumbleEvent(std::uint32_t rumble_event_code, RumbleEvent rumble_event);

        static void SetEventCodes(uint32_t output_event, uint32_t rumble_event);

        [[nodiscard]] const std::string& GetType() const;

        [[nodiscard]] std::uint8_t GetID() const;

    private:
        inline static uint8_t next_id_ = 1;
        const uint8_t id_ = next_id_++;

    protected:
        inline static uint32_t output_event_ = 0;
        inline static uint32_t rumble_event_ = 0;
        std::string type_;
        std::unique_ptr<viiper::ViiperDevice> stream_;
        virtual void OutputCallback(const std::uint8_t* data, std::size_t size) const = 0;
};
#endif