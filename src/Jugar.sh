#!/bin/bash
# jugar.sh - compila y abre el juego en C++
source "$(dirname "$0")/comun.sh"
make -B run
pausa