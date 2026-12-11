#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "CommandListener.h"
#include "JoyConManager.h"
#include "Mappings.h"
#include "PlayerSession.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_hints.h"
#include "SDL3/SDL_joystick.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_sensor.h"
#include "SDL3/SDL_stdinc.h"
#include "SessionManager.h"
#include "ViiperConnection.h"

int main(int /*unused*/, char** /*unused*/) {
    /*
    const auto bytes = viiper::dualshock4::Input{}.to_bytes();
    std::cout << bytes.size() << '\n';
    return bytes.size() == 31 ? 0 : 1;
    */

    std::cout << "Hello, from JoyConnect!\n";
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_COMBINE_JOY_CONS, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_VERTICAL_JOY_CONS, "1");
    SDL_Init(SDL_INIT_GAMEPAD);

    //JoyConFactory::InitFactory();

    const Uint32 command_event = SDL_RegisterEvents(1);
    if (command_event == 0) {
        SDL_Log("Could not register command event: %s", SDL_GetError());
        return 1;
    }
    std::jthread command_listener(CommandListener::Listen, command_event);

    //VIIPERServer::InitServer("127.0.0.1:3245");
    //DS4DeviceState state{};

    ViiperConnection::Init("127.0.0.1");

    SDL_Event event;

    while (true) {

        if (!SDL_WaitEvent(&event)) {
            SDL_Log("SDL_WaitEvent failed: %s", SDL_GetError());
            break;
        }

        if (event.type == command_event) {
            std::unique_ptr<CommandListener::Command> command{
                static_cast<CommandListener::Command*>(event.user.data1)};
            CommandListener::HandleCommand(*command);
            // CommandListener::ListPlayers();
            continue;
        }

        switch (static_cast<SDL_EventType>(event.type)) {
            case SDL_EVENT_QUIT: {
                // Close everything nicely later
                return 0;
            }

            case SDL_EVENT_GAMEPAD_ADDED: {
                SDL_GamepadType type = SDL_GetRealGamepadTypeForID(event.gdevice.which);

                if (type != SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT &&
                    type != SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT &&
                    type != SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR) {
                    std::cout << SDL_GetJoystickNameForID(event.gdevice.which)
                              << " is not a Joy-Con, ignoring\n";
                    break;
                }
                if (!JoyConManager::CreateJoyCon(event.gdevice.which)) {
                    std::cout << "Error creating JoyCon\n";
                    return 1;
                }

                std::optional<SDL_JoystickID> right;
                std::optional<SDL_JoystickID> left;

                if (type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT) {
                    right = event.gdevice.which;
                    std::cout << "Added joy con as right\n";
                } else if (type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT) {
                    left = event.gdevice.which;
                    std::cout << "Added joy con as left\n";
                }

                SessionManager::AddPlayer(left, right, Orientation::JOYCON_VERTICAL, "dualshock4");

                break;
            }

            case SDL_EVENT_GAMEPAD_REMOVED: {
                SessionManager::RemovePlayer(event.gdevice.which);
                //Connections::RemoveJoyCon(event.gdevice.which);
                break;
            }

            case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            case SDL_EVENT_GAMEPAD_BUTTON_UP: {
                JoyConManager::UpdateJoyConButtonState(event.gdevice.which, event.gbutton);
                for (const auto& session : SessionManager::GetPlayers()) {
                    if (session != std::nullopt && session->UsesJoyCon(event.gdevice.which)) {
                        session->SendInput();
                        break;
                    }
                }
                /*
                if (!Mappings::DS4Mapping::send_state(
                        JoyConFactory::GetJoyConSDL_Gamepad(event.gdevice.which), state,
                        VIIPERServer::GetDS4DeviceHandle())) {
                    std::cout << "Output failure with viiper\n";
                }*/

                std::cout << Mappings::GetButtonLabelText(
                    static_cast<SDL_GamepadButton>(event.gbutton.button));

                std::cout << ((event.gbutton.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
                                  ? " pressed down"
                                  : " released")
                          << "\n";

                break;
            }

            case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
                JoyConManager::UpdateJoyConAxisState(event.gdevice.which, event.gaxis);
                for (const auto& session : SessionManager::GetPlayers()) {
                    if (session != std::nullopt && session->UsesJoyCon(event.gdevice.which)) {
                        session->SendInput();
                        break;
                    }
                    /*
                    std::cout << Mappings::GetAxisLabelText(
                        static_cast<SDL_GamepadAxis>(event.gaxis.axis));
                    std::cout << "\n";
                    */
                }
                break;
            }

            case SDL_EVENT_GAMEPAD_SENSOR_UPDATE: {
                const auto& sensor = event.gsensor;

                for (const auto& session : SessionManager::GetPlayers()) {
                    if (!session || session->GetMotionSource() != sensor.which) {
                        continue;
                    }

                    switch (static_cast<SDL_SensorType>(sensor.sensor)) {
                        case SDL_SENSOR_GYRO: {
                            JoyConManager::UpdateJoyConGyroState(sensor.which, event.gsensor);
                            break;
                        }
                        case SDL_SENSOR_ACCEL: {
                            JoyConManager::UpdateJoyConAccelState(sensor.which, event.gsensor);
                            break;
                        }
                        default: {
                            break;
                        }
                    }
                    if (sensor.sensor == SDL_SENSOR_GYRO || sensor.sensor == SDL_SENSOR_ACCEL) {
                        session->SendInput();
                    }
                    break;
                }
                break;
            }

        } /*
    

    //while ((id = SDL_GetGamepads(&count)) == nullptr) {
    while (count == 0 || g_stop_requested == 0) {
        std::cout << "No gamepads detected. Waiting for 5 seconds\n";
        std::this_thread::sleep_for(std::chrono::seconds(5));
        gamepad_ids = SDL_GetGamepads(&count);
    }
    //const char*;

    */

        /*
    int count = 0;

    SDL_JoystickID* raw_joystick_ids = SDL_GetGamepads(&count);

    std::vector<SDL_JoystickID> instance_ids = std::vector<SDL_JoystickID>();

    if (count > 0) {
        for (int num = 0; num < count; ++num) {
            instance_ids.push_back(raw_joystick_ids[num]);
            std::cout << raw_joystick_ids[num] << "\n";
        }
    }

    if (!instance_ids.empty()) {
        const size_t instance_id_num = instance_ids.size();
        for (size_t index = 0; index < instance_id_num; ++index) {
            std::cout << "Controller " << index
                      << " name: " << SDL_GetJoystickNameForID(instance_ids[index]) << "\n";
        }

        std::vector<SDL_Gamepad*> gamepad_ids = std::vector<SDL_Gamepad*>();
        gamepad_ids.reserve(instance_id_num);

        for (size_t count = 0; count < instance_id_num; ++count) {
            SDL_Gamepad* temp_gamepad = SDL_OpenGamepad(instance_ids[count]);
            SDL_SetGamepadPlayerIndex(temp_gamepad, count);
            gamepad_ids.push_back(temp_gamepad);
        }

        gamepad_ids.clear();
        instance_ids.clear();

        SDL_free(raw_joystick_ids);
    }
        */
    }
}
