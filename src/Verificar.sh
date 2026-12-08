#!/bin/bash
# verificar.sh - revisa que el ensamblador haga lo mismo que C++
source "$(dirname "$0")/comun.sh"
make -B verificar-asm ARM="$ARM" CORRER="$CORRER"
pausa