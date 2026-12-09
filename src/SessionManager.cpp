#include "SessionManager.h"
#include <iostream>
#include <optional>
#include <utility>
#include "PlayerSession.h"
#include "ViiperConnection.h"

bool SessionManager::JoyStickIDExists(SDL_JoystickID instance_id) {
    for (int count = 0; count < SessionManager::MAX_PLAYERS; ++count) {
        if (player_arr_[count] != std::nullopt) {
            if (player_arr_[count]->UsesJoyCon(instance_id)) {
                return true;
            }
        }
    }
    return false;
}

bool SessionManager::AddPlayer(std::optional<SDL_JoystickID> left,
                               std::optional<SDL_JoystickID> right, Orientation orientation,
                               const std::string& type) {
    int index = -1;
    for (int count = 0; count < SessionManager::MAX_PLAYERS; ++count) {
        if (player_arr_[count] == std::nullopt) {
            index = count;
            break;
        }
    }
    if (index == -1) {
        std::cout << "Cannot add more players\n";
        return false;
    }

    if (left != std::nullopt) {
        if (JoyStickIDExists(*left)) {
            return false;
        }
    }

    if (right != std::nullopt) {
        if (JoyStickIDExists(*right)) {
            return false;
        }
    }
    player_arr_[index] = PlayerSession(left, right, orientation,
                                       ViiperConnection::CreateVirtualController(type), index + 1);

    if (player_arr_[index] != std::nullopt) {
        return true;
    }
    std::cout << "Error creating new PlayerSession\n";
    return false;
}

bool SessionManager::RemovePlayer(std::optional<SDL_JoystickID> instance_id) {
    if (instance_id == std::nullopt) {
        return false;
    }
    for (auto& session : player_arr_) {
        if (session && session->UsesJoyCon(*instance_id)) {
            session.reset();
            return true;
        }
    }
    return false;
}

const std::array<std::optional<PlayerSession>, SessionManager::MAX_PLAYERS>&
SessionManager::GetPlayers() {
    return player_arr_;
}
