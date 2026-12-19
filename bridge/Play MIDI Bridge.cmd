@echo off
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\play-bridge.ps1" %*
pause
