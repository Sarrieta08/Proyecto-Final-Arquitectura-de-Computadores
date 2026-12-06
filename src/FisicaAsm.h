#pragma once

// Funciones de LogicaFisica hechas en ensamblador (ARM de 32 bits).
// Estan en los archivos .s
//
// Como se pasan los datos (convencion AAPCS):
//   - el primer dato llega en r0, el segundo en r1, el tercero en r2
//   - lo que devuelve la funcion se pone en r0
//   - si se usan r4 a r11 hay que guardarlos con push y sacarlos con pop

#include "EstadoJuego.h"
#include "Impacto.h"

extern "C" {
    void moverBalasAsm(Bala* balas, int dt);
    int  detectarColisionesAsm(EstadoJuego* estado, Impacto* lista);
    void moverAliensAsm(EstadoJuego* estado, int periodo, int dt);
}