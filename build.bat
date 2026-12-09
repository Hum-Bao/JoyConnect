@echo off
if not exist "%~dp0build\build.ninja" (
    cmake --preset "GCC 16.2.0 x86_64-w64-mingw32" -S "%~dp0."
    if errorlevel 1 exit /b 1
)
cmake --build "%~dp0build" --parallel 8
