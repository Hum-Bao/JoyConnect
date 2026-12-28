cmake_minimum_required(VERSION 3.24)
project(JoyConnect VERSION 1.1.2 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output binaries and shared libraries to the same folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.22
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

# Client for standalone VIIPER servers (local or remote).
FetchContent_Declare(
    viiper_client_headers
    URL "https://github.com/Alia5/VIIPER/releases/download/v0.10.1/viiper-cpp-client-library-headers.zip"
    URL_HASH SHA256=90a4b494c67dd437b08cb5bf962d9d66953b4d35e19e7c0d8747b39c4ad89613
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_Declare(
    nlohmann_json
    URL "https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz"
    URL_HASH SHA256=42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(viiper_client_headers nlohmann_json)

# WinLibs puts its OpenSSL development package under <toolchain>/opt.
if(MINGW)
    get_filename_component(mingw_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if(EXISTS "${mingw_bin}/../opt")
        list(APPEND CMAKE_PREFIX_PATH "${mingw_bin}/../opt")
    endif()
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

add_library(JoyConnectCore STATIC
    src/JoyCon.cpp
    src/JoyConState.cpp
    src/JoyConManager.cpp
    src/Mappings.cpp
    src/PlayerSession.cpp
    src/SessionManager.cpp
    src/ViiperConnection.cpp
    src/VirtualController.cpp
    src/Xbox360Controller.cpp
    src/DualShock4Controller.cpp
    src/CommandListener.cpp
    src/ConfigReader.cpp
)
target_include_directories(JoyConnectCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(JoyConnectCore PUBLIC SDL3::SDL3 Threads::Threads VIIPER::Client)

add_executable(${PROJECT_NAME}
    src/main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE JoyConnectCore)

if(MINGW AND OPENSSL_CRYPTO_LIBRARY MATCHES "\\.dll\\.a$")
    get_filename_component(crypto_lib_dir "${OPENSSL_CRYPTO_LIBRARY}" DIRECTORY)
    string(REGEX MATCH "^[0-9]+" JOYCONNECT_OPENSSL_MAJOR "${OPENSSL_VERSION}")

    find_file(JOYCONNECT_CRYPTO_DLL
        NAMES "libcrypto-${JOYCONNECT_OPENSSL_MAJOR}-x64.dll"
        PATHS "${crypto_lib_dir}/../bin"
        NO_DEFAULT_PATH
        REQUIRED
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${JOYCONNECT_CRYPTO_DLL}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        VERBATIM
    )
endif()

# Portable install & CPack ZIP packaging (used by CI/CD)
install(TARGETS ${PROJECT_NAME}
    RUNTIME_DEPENDENCY_SET joyconnect_deps
    RUNTIME DESTINATION .
)

if(MINGW)
    set(JOYCONNECT_DLL_DIRS "${mingw_bin}")
    if(EXISTS "${mingw_bin}/../opt/bin")
        list(APPEND JOYCONNECT_DLL_DIRS "${mingw_bin}/../opt/bin")
    endif()

    install(RUNTIME_DEPENDENCY_SET joyconnect_deps
        PRE_EXCLUDE_REGEXES "^api-ms-.*" "^ext-ms-.*"
        POST_EXCLUDE_REGEXES
            ".*[\\\\/][Ss][Yy][Ss][Tt][Ee][Mm]32[\\\\/].*"
            ".*[\\\\/][Ss][Yy][Ss][Ww][Oo][Ww]64[\\\\/].*"
        DIRECTORIES ${JOYCONNECT_DLL_DIRS}
        RUNTIME DESTINATION .
    )
endif()

install(FILES 
    "${CMAKE_SOURCE_DIR}/README.md" 
    "${CMAKE_SOURCE_DIR}/config.json" 
    DESTINATION .
)

set(CPACK_GENERATOR "ZIP")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)
include(CPack)