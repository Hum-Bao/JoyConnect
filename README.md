# JoyConnect

JoyConnect is a C++20 utility that maps Nintendo Switch Joy-Con controllers to virtual gamepads on Windows using **SDL3** for input and **VIIPER** for virtual controller emulation.

## Features

- Automatically detects connected Left and Right Joy-Cons via SDL3 (kept separate by default so they can be used individually or paired).
- Supports up to **4 players** simultaneously.
- Virtual controller support: **DualShock 4** (default on connect) and **Xbox 360**.
- Motion input forwarding (gyroscope & accelerometer) and rumble/vibration feedback from the virtual controller back to the Joy-Cons.
- Interactive console commands to **list**, **join**, **split**, and **rotate** Joy-Cons live without restarting.

## Requirements

- **Windows (x64)**
- **[VIIPER](https://github.com/Alia5/VIIPER/releases/tag/v0.10.1) (`v0.10.1`)** — `viiper-windows-amd64.exe` is **not** bundled with JoyConnect releases and must be downloaded separately.

> **Note:** Make sure the VIIPER server version matches the version JoyConnect was built against (`v0.10.1`).

## Running a Release Build

1. Download the latest `JoyConnect-v*-windows-x64.zip` from the [Releases](https://github.com/Hum-Bao/JoyConnect/releases) page and extract it to a folder.
   - Required runtime DLLs (OpenSSL `libcrypto` and MinGW runtime libraries) are already bundled inside the zip.
2. Download **`viiper-windows-amd64.exe`** (`v0.10.1`) from the [VIIPER releases page](https://github.com/Alia5/VIIPER/releases/tag/v0.10.1) and start it.
   - By default, JoyConnect connects to VIIPER at `127.0.0.1:3242`.
3. Run `JoyConnect.exe` and connect your Joy-Cons to Windows via Bluetooth.

## Console Commands

While JoyConnect is running, type any of the following commands into the console (case-insensitive):

| Command | Description |
| --- | --- |
| `list` | List active player sessions, virtual controller type, and Left/Right Joy-Con IDs. |
| `join <player1> <player2>` | Combine two single Joy-Con sessions into one paired player controller. |
| `split <player>` | Split a paired Joy-Con session back into two separate players. |
| `rotate <player>` | Toggle a player's orientation between vertical and horizontal. |
| `rotate all` | Toggle orientation for all connected players. |
| `q` / `quit` | Exit JoyConnect. |

## Building from Source

### Prerequisites

- **CMake** 3.24+
- **Ninja**
- **MinGW-w64 GCC** with C++20 support (e.g. WinLibs or MSYS2 `UCRT64`)
- **OpenSSL** (`Crypto` component development files)
- **Git** (used by CMake `FetchContent`)

### Dependencies (fetched automatically)

| Dependency | Version | Notes |
| --- | --- | --- |
| [SDL3](https://github.com/libsdl-org/SDL) | `release-3.4.22` | Statically linked (`VIDEO`/`AUDIO`/`DIALOG`/`TRAY`/`TEST` disabled) |
| [VIIPER C++ Client Headers](https://github.com/Alia5/VIIPER) | `v0.10.1` | Header-only client (SHA-256 pinned in `CMakeLists.txt`) |
| [nlohmann/json](https://github.com/nlohmann/json) | `v3.12.0` | Header-only (SHA-256 pinned in `CMakeLists.txt`) |
| OpenSSL | System / toolchain | Required by VIIPER's client headers |

### Build with CMake (MSYS2 UCRT64 / MinGW-w64)

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=gcc \
  -DCMAKE_CXX_COMPILER=g++
cmake --build build --parallel
```

To package a self-contained portable `.zip` (bundling `JoyConnect.exe`, runtime DLLs, and `README.md`):

```bash
cpack --config build/CPackConfig.cmake -G ZIP -B dist
```

### Local Windows Helper Scripts

If you have a local `CMakePresets.json` configured with the `GCC 16.2.0 x86_64-w64-mingw32` preset (ignored by Git):

- `build.bat` — configures (if needed) and builds into `build\`.
- `run.bat` — runs `build\Debug\JoyConnect.exe`.
