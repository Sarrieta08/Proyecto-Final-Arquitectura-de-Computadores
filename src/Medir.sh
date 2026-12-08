#!/bin/bash
# medir.sh - mide C++ contra ensamblador y calcula la ley de Amdahl
# Los resultados quedan en resultados.txt
source "$(dirname "$0")/comun.sh"
if [ "$CORRER" != "" ]; then
    echo "OJO: aqui el ensamblador corre simulado, estos tiempos NO sirven para el informe."
    echo "Las mediciones de verdad se hacen en la Raspberry."
    echo ""
fi
echo "Esto tarda unos minutos, no cierres la ventana..."
echo ""
make -B medir ARM="$ARM" CORRER="$CORRER"
pausa