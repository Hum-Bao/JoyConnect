#ifndef PLAYERSESSION_H
#define PLAYERSESSION_H

#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include "JoyConState.h"
#include "SDL3/SDL_joystick.h"
#include "VirtualController.h"

enum class Orientation : std::uint8_t { JOYCON_HORIZONTAL, JOYCON_VERTICAL, JOYCON_DUAL };

class PlayerSession {
    public:
        // ~PlayerSession() = default;
        PlayerSession(std::optional<SDL_JoystickID> left, std::optional<SDL_JoystickID> right,
                      Orientation orientation, std::unique_ptr<VirtualController> output_controller,
                      int player_num);

        [[nodiscard]] bool UsesJoyCon(SDL_JoystickID id) const;
        [[nodiscard]] bool UsesVirtualController(uint8_t id) const;

        void UpdateButtons();
        void UpdateAxes();
        void UpdateMotion(const JoyConState& source);
        void SendInput() const;

        void RefreshState();

        [[nodiscard]] std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>>
        GetJoystickIDs() const;

        [[nodiscard]] int GetPlayerNum() const;

        [[nodiscard]] std::optional<SDL_JoystickID> GetMotionSource() const;

        [[nodiscard]] bool EnableGyro() const;
        [[nodiscard]] bool DisableGyro() const;

        [[nodiscard]] const std::unique_ptr<VirtualController>& GetOutputController() const;

        void SetRumble(uint8_t low_freq, uint8_t high_freq);

        [[nodiscard]] Orientation GetOrientation() const;
        void RotateOrientation();
        void SetOrientation(Orientation orientation);

        void SetLeftJoystickID(std::optional<SDL_JoystickID> instance_id);
        void SetRightJoystickID(std::optional<SDL_JoystickID> instance_id);

    private:
        std::optional<SDL_JoystickID> left_;
        std::optional<SDL_JoystickID> right_;
        Orientation orientation_;
        PlayerState player_state_;
        std::unique_ptr<VirtualController> output_controller_;
        int player_num_;
};

#endif