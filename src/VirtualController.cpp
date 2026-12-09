#include "VirtualController.h"

VirtualController::VirtualController(std::string type, std::unique_ptr<viiper::ViiperDevice> stream)
    : type_(std::move(type)), stream_(std::move(stream)) {}

[[nodiscard]] const std::string& VirtualController::GetType() const {
    return type_;
}