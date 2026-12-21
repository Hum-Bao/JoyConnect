#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "CommandListener.h"
#include "ConfigReader.h"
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
#include "VirtualController.h"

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

    const Uint32 output_event = SDL_RegisterEvents(1);
    if (output_event == 0) {
        SDL_Log("Could not register output event: %s", SDL_GetError());
        return 1;
    }

    const Uint32 rumble_event = SDL_RegisterEvents(1);
    if (rumble_event == 0) {
        SDL_Log("Could not register rumble event: %s", SDL_GetError());
        return 1;
    }

    VirtualController::SetEventCodes(output_event, rumble_event);

    //VIIPERServer::InitServer("127.0.0.1:3245");
    //DS4DeviceState state{};

    ConfigReader::Init();
    std::pair<std::string, int> viiper_info = ConfigReader::ReadViiperConfig();

    std::string address;
    int port = 0;
    if (viiper_info.first.empty()) {
        std::cout << "Could not load host and port from config file\n";
        address = "127.0.0.1";
        port = 3242;
    } else {
        address = viiper_info.first;
        port = viiper_info.second;
    }

    std::cout << "Attempting to connect to VIIPER server at " << address << ":" << port << "\n";

    if (!ViiperConnection::Init(address, port)) {
        return 1;
    }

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

        if (event.type == rumble_event) {
            std::unique_ptr<VirtualController::RumbleEvent> rumble{
                static_cast<VirtualController::RumbleEvent*>(event.user.data1)};
            PlayerSession* session = SessionManager::FindSessionByVirtualControllerID(rumble->id);
            if (session != nullptr) {
                session->SetRumble(rumble->low_freq, rumble->high_freq);
            } else {
                std::cerr << "Cannot find session belonging to rumble event\n";
            }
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
                JoyConManager::DestroyJoyCon(event.gdevice.which);
                break;
            }

            case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            case SDL_EVENT_GAMEPAD_BUTTON_UP: {
                const auto& button = event.gbutton;

                JoyConManager::UpdateJoyConButtonState(button);
                auto* session = SessionManager::FindSessionByJoyCon(button.which);

                if (session != nullptr) {
                    session->UpdateButtons();
                }
                break;

                std::cout << Mappings::GetButtonLabelText(
                    static_cast<SDL_GamepadButton>(event.gbutton.button));

                std::cout << ((event.gbutton.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
                                  ? " pressed down"
                                  : " released")
                          << "\n";

                break;
            }

            case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
                JoyConManager::UpdateJoyConAxesState(event.gaxis.which, event.gaxis);
                auto* session = SessionManager::FindSessionByJoyCon(event.gaxis.which);
                if (session != nullptr) {
                    session->UpdateAxes();
                }
                break;
            }

            case SDL_EVENT_GAMEPAD_SENSOR_UPDATE: {
                const auto& sensor = event.gsensor;
                auto* session = SessionManager::FindSessionByJoyCon(event.gsensor.which);

                if (session == nullptr || session->GetMotionSource() != sensor.which) {
                    break;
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
                    const auto* source = JoyConManager::GetJoyConState(sensor.which);
                    if ((source != nullptr) && source->HasCompleteMotionSample()) {
                        session->UpdateMotion(*source);
                    }
                }
                break;

                break;
            }
        }
    }
}
