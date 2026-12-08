@echo off
REM Doble clic para compilar y jugar Space Invaders (version C++)
cd /d "%~dp0"
wsl make run
echo.
pause