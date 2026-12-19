@echo off
wsl.exe -d Debian --cd "%~dp0." bash tools/amiga.sh build miditest
pause
