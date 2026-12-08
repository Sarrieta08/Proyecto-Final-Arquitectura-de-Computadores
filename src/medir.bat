@echo off
REM Doble clic para medir C++ contra ensamblador
REM Los resultados quedan en resultados_O0.txt y resultados_O2.txt
cd /d "%~dp0"
wsl make medir
echo.
pause