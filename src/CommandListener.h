#ifndef COMMANDLISTENER_H
#define COMMANDLISTENER_H

#include <SDL3/SDL_stdinc.h>
#include <cstdint>

class CommandListener {
    public:
        enum class CommandType : std::uint8_t { List, Join, Split, Rotate, Quit };

        struct Command {
                CommandType type{};
                int first_player = 0;
                int second_player = 0;
        };

        static void Listen(Uint32 command_event);
        static void ListPlayers();
        static void HandleCommand(const Command& command);

    private:
        static bool PushCommand(Uint32 command_event, Command command);
};
#endif
