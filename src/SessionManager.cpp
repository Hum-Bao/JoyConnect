#include "SessionManager.h"
#include <array>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include "PlayerSession.h"
#include "SDL3/SDL_joystick.h"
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
    player_arr_[index].emplace(left, right, orientation,
                               ViiperConnection::CreateVirtualController(type), index + 1);
    if (!player_arr_[index]->EnableGyro()) {
        std::cerr << "Error initializing gyro on creation\n";
    }

    if (player_arr_[index] != std::nullopt) {
        player_arr_[index]->RefreshState();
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
            if (!session->DisableGyro()) {
                std::cerr << "Error disabling gyro on player leave\n";
            }
            session->SetRumble(0, 0);
            session.reset();
            return true;
        }
    }
    return false;
}

PlayerSession* SessionManager::FindSessionByJoyCon(SDL_JoystickID instance_id) {
    for (auto& session : player_arr_) {
        if (session && session->UsesJoyCon(instance_id)) {
            return &*session;
        }
    }
    return nullptr;
}

PlayerSession* SessionManager::FindSessionByVirtualControllerID(std::uint8_t id) {
    for (auto& session : player_arr_) {
        if (session && session->UsesVirtualController(id)) {
            return &*session;
        }
    }
    return nullptr;
}

const std::array<std::optional<PlayerSession>, SessionManager::MAX_PLAYERS>&
SessionManager::GetPlayers() {
    return player_arr_;
}

bool SessionManager::JoinControllers(int first_player, int second_player) {
    if (first_player > MAX_PLAYERS || first_player < 1 || second_player > MAX_PLAYERS ||
        second_player < 1) {
        std::cerr << "Invalid player indices\n";
        return false;
    }

    first_player--;
    second_player--;

    std::optional<PlayerSession>& first_session = player_arr_[first_player];
    std::optional<PlayerSession>& second_session = player_arr_[second_player];

    if (first_session == std::nullopt || second_session == std::nullopt) {
        std::cerr << "Player session could not be found\n";
        return false;
    }

    std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>> first_controllers =
        first_session->GetJoystickIDs();

    std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>> second_controllers =
        second_session->GetJoystickIDs();

    if (first_controllers.first != std::nullopt && first_controllers.second != std::nullopt) {
        std::cerr << "No available controller slot\n";
        return false;
    }

    if (second_controllers.first != std::nullopt && second_controllers.second != std::nullopt) {
        std::cerr << "Player: " << second_player
                  << " has both Joy-Cons attached. Split them first before joining\n";
        return false;
    }

    if (first_controllers.first != std::nullopt) {
        if (second_controllers.second == std::nullopt) {
            std::cerr << "Cannot find a matching right Joy-Con to join\n";
            return false;
        }
        SDL_JoystickID second_controller_id = second_controllers.second.value();
        if (second_controllers.first == std::nullopt) {
            if (!RemovePlayer(second_controllers.second)) {
                std::cerr << "Error deleting second player session\n";
                return false;
            }
            //second_session.reset();
        }
        first_session->SetRightJoystickID(second_controller_id);
    } else if (first_controllers.second != std::nullopt) {
        if (second_controllers.first == std::nullopt) {
            std::cerr << "Cannot find a matching left Joy-Con to join\n";
            return false;
        }
        SDL_JoystickID second_controller_id = second_controllers.first.value();
        if (second_controllers.second == std::nullopt) {
            if (!RemovePlayer(second_controllers.first)) {
                std::cerr << "Error deleting second player session\n";
                return false;
            }
            second_session.reset();
        }
        first_session->SetLeftJoystickID(second_controller_id);
    }
    first_session->SetOrientation(Orientation::JOYCON_VERTICAL);
    if (!first_session->EnableGyro()) {
        std::cerr << "Error enabling gyro on join\n";
    }

    first_session->RefreshState();
    return true;
}

bool SessionManager::SplitController(int first_player) {
    if (first_player > MAX_PLAYERS || first_player < 1) {
        std::cerr << "Invalid player indices\n";
        return false;
    }
    first_player--;

    std::optional<PlayerSession>& first_session = player_arr_[first_player];

    if (first_session == std::nullopt) {
        std::cerr << "Player session could not be found\n";
        return false;
    }

    std::pair<std::optional<SDL_JoystickID>, std::optional<SDL_JoystickID>> first_controllers =
        first_session->GetJoystickIDs();

    if (first_controllers.first == std::nullopt || first_controllers.second == std::nullopt) {
        std::cerr << "Cannot split Joy-Cons, only one is currently connected to this player\n";
        return false;
    }

    SDL_JoystickID left_instance_id = first_controllers.first.value();
    first_session->SetLeftJoystickID(std::nullopt);

    if (!SessionManager::AddPlayer(first_controllers.first, std::nullopt,
                                   first_session->GetOrientation(),
                                   first_session->GetOutputController()->GetType())) {
        std::cout << "Error creating new player\n";
        first_session->SetLeftJoystickID(left_instance_id);
        return false;
    }
    first_session->RefreshState();

    return true;
}

bool SessionManager::RotateHelper(int first_index, int last_index) {
    for (int count = first_index; count < last_index; count++) {
        auto& session = player_arr_[count];
        if (session != std::nullopt) {
            const auto& controllers = session->GetJoystickIDs();
            if (controllers.first != std::nullopt && controllers.second != std::nullopt) {
                std::cerr << "Cannot rotate two Joy-Cons attached to the same player\n";
                continue;
            }
            session->RotateOrientation();
            session->RefreshState();
        }
    }
    return true;
}

bool SessionManager::RotateController(int first_player) {
    if (first_player == MAX_PLAYERS + 1) {
        return RotateHelper(0, MAX_PLAYERS);
    }
    if (first_player < 1 || first_player > MAX_PLAYERS) {
        std::cerr << "Invalid player index\n";
        return false;
    }
    return RotateHelper(first_player - 1, first_player);
}
