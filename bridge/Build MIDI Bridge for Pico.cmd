@echo off
wsl.exe -d Debian --cd "%~dp0." bash tools/pico.sh build midibridge pico
pause
