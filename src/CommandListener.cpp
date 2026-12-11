#include "CommandListener.h"

#include <SDL3/SDL_events.h>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <queue>
#include <ranges>
#include <string>
#include "SessionManager.h"

void CommandListener::Listen(Uint32 command_event) {
    std::string command;
    const char delimiter = ' ';
    //std::queue<CommandListener::Command> command_queue;

    while (std::getline(std::cin, command)) {
        auto split_view =
            command | std::views::split(delimiter) | std::views::transform([](auto&& rng) {
                return std::string_view(rng.begin(), rng.end());
            });
        std::vector<std::string_view> split_command(split_view.begin(), split_view.end());

        std::string command_type(split_command[0].size(), '\0');
        std::ranges::transform(split_command[0], command_type.begin(),
                               [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (command_type == "list") {
            CommandListener::Command command{.type = CommandListener::CommandType::List};
            PushCommand(command_event, command);
            continue;
        }
        if (command_type == "split") {
            if (split_command.size() < 2) {
                std::cerr << "Invalid amount of arguments: " << split_command.size()
                          << ". Expected: " << 2 << "\n";
                continue;
            }
            int player_1 = 0;
            auto [ptr, ec] =
                std::from_chars(split_command[1].data(),
                                split_command[1].data() + split_command[1].size(), player_1);

            if (ec == std::errc() && ptr == split_command[1].data() + split_command[1].size()) {
                std::cout << "Parsed: " << player_1 << '\n';
            } else if (ec == std::errc::invalid_argument) {
                std::cout << "Not a valid number.\n";
            } else if (ec == std::errc::result_out_of_range) {
                std::cout << "Number out of range for int.\n";
            } else {
                std::cout << "Trailing characters found.\n";
            }
            CommandListener::Command command{
                .type = CommandListener::CommandType::Split,
                .first_player = player_1,
            };
            PushCommand(command_event, command);
            continue;
        }
        if (command_type == "join") {
            if (split_command.size() < 3) {
                std::cerr << "Invalid amount of arguments: " << split_command.size()
                          << ". Expected: " << 3 << "\n";
                continue;
            }
            int player_1 = 0;
            int player_2 = 0;
            auto [ptr, ec] =
                std::from_chars(split_command[1].data(),
                                split_command[1].data() + split_command[1].size(), player_1);
            auto [ptr2, ec2] =
                std::from_chars(split_command[2].data(),
                                split_command[2].data() + split_command[2].size(), player_2);

            if ((ec == std::errc() && ec2 == std::errc()) &&
                (ptr == split_command[1].data() + split_command[1].size() &&
                 ptr2 == split_command[2].data() + split_command[2].size())) {
                std::cout << "Parsed: " << player_1 << " " << player_2 << '\n';
            } else if (ec == std::errc::invalid_argument || ec2 == std::errc::invalid_argument) {
                std::cout << "Not a valid number.\n";
            } else if (ec == std::errc::result_out_of_range ||
                       ec2 == std::errc::result_out_of_range) {
                std::cout << "Number out of range for int.\n";
            } else {
                std::cout << "Trailing characters found.\n";
            }
            CommandListener::Command command{
                .type = CommandListener::CommandType::Join,
                .first_player = player_1,
                .second_player = player_2,
            };
            PushCommand(command_event, command);
            continue;
        }
        if (command_type == "rotate") {
            if (split_command.size() < 2) {
                std::cerr << "Invalid amount of arguments: " << split_command.size()
                          << ". Expected: " << 2 << "\n";
                continue;
            }
            int player_1 = 0;
            if (split_command[1] == "all") {
                player_1 = SessionManager::MAX_PLAYERS + 1;
            } else {
                auto [ptr, ec] =
                    std::from_chars(split_command[1].data(),
                                    split_command[1].data() + split_command[1].size(), player_1);
                if (ec == std::errc() && ptr == split_command[1].data() + split_command[1].size()) {
                    std::cout << "Parsed: " << player_1 << '\n';
                } else if (ec == std::errc::invalid_argument) {
                    std::cout << "Not a valid number.\n";
                } else if (ec == std::errc::result_out_of_range) {
                    std::cout << "Number out of range for int.\n";
                } else {
                    std::cout << "Trailing characters found.\n";
                }
            }

            CommandListener::Command command{
                .type = CommandListener::CommandType::Rotate,
                .first_player = player_1,
            };
            PushCommand(command_event, command);
            continue;
        }
        if (command_type == "q" || command_type == "quit") {
            SDL_Event event{};
            event.type = SDL_EVENT_QUIT;
            if (!SDL_PushEvent(&event)) {
                std::cerr << "Quit error\n";
            }
            return;
        }
    }
}

void CommandListener::ListPlayers() {
    bool found = false;
    for (const auto& player : SessionManager::GetPlayers()) {
        if (!player) {
            continue;
        }
        found = true;
        const auto [left, right] = player->GetJoystickIDs();
        std::cout << "Player " << player->GetPlayerNum() << "   "
                  << player->GetOutputController()->GetType() << "  "
                  << (left ? std::to_string(*left) : "") << " "
                  << (right ? std::to_string(*right) : "") << "\n";
    }
    if (!found) {
        std::cout << "No players are connected\n";
    }
}

bool CommandListener::PushCommand(Uint32 command_event, Command command) {
    auto payload = std::make_unique<Command>(command);

    SDL_Event event{};
    event.type = command_event;
    event.user.data1 = payload.release();

    if (!SDL_PushEvent(&event)) {
        std::cerr << "Could not queue " << event.type << " command: " << SDL_GetError() << "\n";
        delete static_cast<Command*>(event.user.data1);
        return false;
    }
    return true;
}

void CommandListener::HandleCommand(const Command& command) {
    switch (command.type) {
        case CommandType::List: {
            CommandListener::ListPlayers();
            break;
        }
        case CommandType::Join: {
            if (!SessionManager::JoinControllers(command.first_player, command.second_player)) {
                std::cerr << "Error joining players\n";
            }

            // Join command
            break;
        }
        case CommandType::Split: {
            if (!SessionManager::SplitController(command.first_player)) {
                std::cerr << "Error splitting controllers\n";
            }
            // Split command
            break;
        }
        case CommandType::Rotate: {
            if (!SessionManager::RotateController(command.first_player)) {
                std::cerr << "Error rotating controller\n";
            }
            break;
        }
        case CommandType::Quit: {
            // Quit program
            SDL_Event event{};
            event.type = SDL_EVENT_QUIT;
            if (!SDL_PushEvent(&event)) {
                std::cerr << "Quit error\n";
            }
            break;
        }
    }
}
