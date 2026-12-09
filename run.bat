@echo off
if not exist "%~dp0build\Debug\JoyConnect.exe" (
    echo JoyConnect.exe is missing. Run build.bat first.
    exit /b 1
)
"%~dp0build\Debug\JoyConnect.exe"
