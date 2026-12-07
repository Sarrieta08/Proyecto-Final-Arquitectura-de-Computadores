@echo off
REM Doble clic para revisar que el ensamblador hace lo mismo que C++
cd /d "%~dp0"
wsl make verificar-asm
echo.
pause