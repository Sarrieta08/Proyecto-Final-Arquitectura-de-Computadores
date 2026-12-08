#!/bin/bash
# jugar-asm.sh - compila y abre el juego con las funciones en ensamblador
source "$(dirname "$0")/comun.sh"
make -B run-asm ARM="$ARM" CORRER="$CORRER"
pausa
