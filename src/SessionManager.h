#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include "PlayerSession.h"
#include "SDL3/SDL_joystick.h"

class SessionManager {
    public:
        inline const static int MAX_PLAYERS = 4;

        static bool JoyStickIDExists(SDL_JoystickID instance_id);

        static bool AddPlayer(std::optional<SDL_JoystickID> left,
                              std::optional<SDL_JoystickID> right, Orientation orientation,
                              const std::string& type);

        static bool RemovePlayer(std::optional<SDL_JoystickID> instance_id);

        static PlayerSession* FindSessionByJoyCon(SDL_JoystickID instance_id);
        static PlayerSession* FindSessionByVirtualControllerID(std::uint8_t id);

        static const std::array<std::optional<PlayerSession>, SessionManager::MAX_PLAYERS>&
        GetPlayers();

        static bool JoinControllers(int first_player, int second_player);
        static bool SplitController(int first_player);
        static bool RotateController(int first_player);

    private:
        inline static std::array<std::optional<PlayerSession>, SessionManager::MAX_PLAYERS>
            player_arr_{};
        static bool RotateHelper(int first_index, int last_index);
        // Implement later
        static bool RefreshSensors(SDL_JoystickID instance_id);
};
#endif