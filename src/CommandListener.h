#ifndef COMMANDLISTENER_H
#define COMMANDLISTENER_H

#include <cstdint>
#include <string_view>

class CommandListener {
    public:
        enum class CommandType : std::uint8_t { List, Join, Split, Rotate, Quit };

        struct Command {
                CommandType type{};
                int first_player = 0;
                int second_player = 0;
        };

        static void Listen(uint32_t command_event);
        static void ListPlayers();
        static void HandleCommand(const Command& command);

    private:
        static bool PushCommand(uint32_t command_event, Command command);
        static bool ParseInt(std::string_view token, int& out);
};
#endif
