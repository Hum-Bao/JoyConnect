#ifndef VIRTUALCONTROLLER_H
#define VIRTUALCONTROLLER_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>
#include <viiper/device.hpp>
#include "PlayerState.h"

//TODO: Make VirtualController input persistent as well - Hum-Bao

class VirtualController {
    public:
        struct RumbleEvent {
                uint8_t id;
                uint8_t low_freq;
                uint8_t high_freq;
        };

        virtual ~VirtualController() = default;
        explicit VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream,
                                   std::size_t output_packet_size);

        virtual void Send(const PlayerState& state) const = 0;

        void ListenForOutput();

        static bool PushRumbleEvent(std::uint32_t rumble_event_code, RumbleEvent rumble_event);

        static void SetEventCodes(uint32_t output_event, uint32_t rumble_event);

        [[nodiscard]] const std::string& GetType() const;

        [[nodiscard]] std::uint8_t GetID() const;

    private:
        inline static uint8_t next_id_ = 1;
        const uint8_t id_ = next_id_++;
        std::vector<std::uint8_t> buffer_;
        std::size_t output_packet_size_;

        void OutputCallback(const std::uint8_t* data, std::size_t size);

    protected:
        inline static uint32_t output_event_ = 0;
        inline static uint32_t rumble_event_ = 0;
        std::string type_;
        std::unique_ptr<viiper::ViiperDevice> stream_;
        virtual void HandleOutputReport(std::span<const std::uint8_t> report) const = 0;
};
#endif