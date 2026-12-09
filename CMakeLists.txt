cmake_minimum_required(VERSION 3.24)
project(JoyConnect VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#add_executable(JoyConnect main.cpp)

# Output binaries and shared libraries (like SDL3.dll) to the same folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.22  # Replace with your desired release tag
    GIT_SHALLOW    TRUE
)
# SDL only handles controller input. Video also controls rendering, GPU, and camera.
set(SDL_VIDEO OFF CACHE BOOL "Build SDL video support" FORCE)
set(SDL_AUDIO OFF CACHE BOOL "Build SDL audio support" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "Build SDL file dialog support" FORCE)
set(SDL_TRAY OFF CACHE BOOL "Build SDL system tray support" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Build SDL's test support library" FORCE)

# Prefer static linking so the linker can strip any remaining dead code
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

set(VIIPER_VERSION "0.9.0")
# Client for standalone VIIPER servers (local or remote).
FetchContent_Declare(
    viiper_client_headers
    URL "https://github.com/Alia5/VIIPER/releases/download/v${VIIPER_VERSION}/viiper-cpp-client-library-headers.zip"
    #URL "https://github.com/Alia5/VIIPER/releases/download/dev-snapshot/cpp-client-library-headers-Snapshot.zip"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_Declare(
    nlohmann_json
    URL "https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(viiper_client_headers nlohmann_json)

# WinLibs puts its OpenSSL development package under <toolchain>/opt.
if(MINGW)
    get_filename_component(mingw_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    list(APPEND CMAKE_PREFIX_PATH "${mingw_bin}/../opt")
endif()
find_package(OpenSSL REQUIRED COMPONENTS Crypto)

find_path(VIIPER_CLIENT_INCLUDE_DIR viiper/viiper.hpp
    PATHS "${viiper_client_headers_SOURCE_DIR}" "${viiper_client_headers_SOURCE_DIR}/include"
    NO_DEFAULT_PATH NO_CACHE REQUIRED
)
add_library(viiper_client INTERFACE)
add_library(VIIPER::Client ALIAS viiper_client)
target_include_directories(viiper_client SYSTEM INTERFACE "${VIIPER_CLIENT_INCLUDE_DIR}")
target_compile_definitions(viiper_client INTERFACE
    "VIIPER_JSON_INCLUDE=<nlohmann/json.hpp>"
    VIIPER_JSON_NAMESPACE=nlohmann
    VIIPER_JSON_TYPE=json
)
target_link_libraries(viiper_client INTERFACE nlohmann_json::nlohmann_json OpenSSL::Crypto)
if(WIN32)
    target_link_libraries(viiper_client INTERFACE ws2_32)
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_executable(${PROJECT_NAME} src/main.cpp src/JoyCon.cpp src/JoyConState.cpp src/JoyConManager.cpp src/Mappings.cpp src/PlayerSession.cpp src/PlayerState.cpp src/SessionManager.cpp
    src/ViiperConnection.cpp src/VirtualController.cpp src/Xbox360Controller.cpp src/DualShock4Controller.cpp src/CommandListener.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 Threads::Threads VIIPER::Client)

if(MINGW AND OPENSSL_CRYPTO_LIBRARY MATCHES "\\.dll\\.a$")
    get_filename_component(crypto_lib_dir "${OPENSSL_CRYPTO_LIBRARY}" DIRECTORY)

    find_file(JOYCONNECT_CRYPTO_DLL
        NAMES libcrypto-3-x64.dll
        PATHS "${crypto_lib_dir}/../bin"
        NO_DEFAULT_PATH
        REQUIRED
    )

    add_custom_command(TARGET JoyConnect POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${JOYCONNECT_CRYPTO_DLL}"
                "$<TARGET_FILE_DIR:JoyConnect>"
        VERBATIM
    )
endif()
