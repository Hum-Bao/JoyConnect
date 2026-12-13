#ifndef VIRTUALCONTROLLER_H
#define VIRTUALCONTROLLER_H

#include <memory>
#include <string>
#include <viiper/device.hpp>
#include "PlayerState.h"

//TODO: Make VirtualController input persistent as well - Hum-Bao

class VirtualController {
    public:
        virtual ~VirtualController() = default;
        explicit VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream);

        virtual void Send(const PlayerState& state) const = 0;

        [[nodiscard]] const std::string& GetType() const;

    protected:
        std::string type_;
        std::unique_ptr<viiper::ViiperDevice> stream_;
};
#endif