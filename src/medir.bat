@echo off
REM Doble clic para medir C++ contra ensamblador
REM Los resultados quedan en resultados.txt
cd /d "%~dp0"
wsl make -B medir
echo.
pause