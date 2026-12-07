// verificar_asm.cpp
// Revisa que las funciones en ensamblador hagan lo mismo que las de C++.
// Pone datos al azar, corre las dos versiones y compara los resultados.
//
// Compilar y correr:  make verificar-asm

#include <iostream>
#include <cstdlib>
#include "LogicaFisica.h"

using namespace std;

// numero al azar entre minimo y maximo
int azar(int minimo, int maximo) {
    return minimo + rand() % (maximo - minimo + 1);
}

// pone las balas al azar
void balasAlAzar(EstadoJuego& e) {
    for (int b = 0; b < MAX_BALAS; b++) {
        e.balas[b].activa = (azar(0, 3) != 0);
        e.balas[b].fila = azar(0, 24);
        e.balas[b].columna = azar(0, 79);
        e.balas[b].acumulador = azar(0, 100);
        if (b == 0) {
            e.balas[b].direccion = -1;
            e.balas[b].periodo = PERIODO_BALA_JUGADOR_MS;
        } else {
            e.balas[b].direccion = 1;
            e.balas[b].periodo = PERIODO_BALA_ENEMIGA_MS;
        }
    }
}

// true si las balas de los dos estados son iguales
bool balasIguales(EstadoJuego& a, EstadoJuego& b) {
    for (int i = 0; i < MAX_BALAS; i++) {
        if (a.balas[i].activa != b.balas[i].activa) return false;
        if (a.balas[i].fila != b.balas[i].fila) return false;
        if (a.balas[i].columna != b.balas[i].columna) return false;
        if (a.balas[i].acumulador != b.balas[i].acumulador) return false;
    }
    return true;
}

// pone todo el estado al azar (aliens, nave, barreras y balas)
// uso filas y columnas cercanas para que si haya choques
void estadoAlAzar(EstadoJuego& e) {
    for (int a = 0; a < MAX_ALIENS; a++) {
        e.aliens[a].vivo = (azar(0, 2) != 0);
        e.aliens[a].fila = azar(14, 23);
        e.aliens[a].columna = azar(0, 30);
    }
    e.nave.fila = FILA_NAVE;
    e.nave.columna = azar(0, 30);
    for (int r = 0; r < MAX_BARRERAS; r++) {
        e.barreras[r].fila = azar(15, 20);
        e.barreras[r].columna = azar(0, 30);
        for (int cf = 0; cf < ALTO_BARRERA; cf++) {
            for (int cc = 0; cc < ANCHO_BARRERA; cc++) {
                e.barreras[r].celdas[cf][cc] = azar(-1, 3);
            }
        }
    }
    for (int b = 0; b < MAX_BALAS; b++) {
        e.balas[b].activa = (azar(0, 3) != 0);
        e.balas[b].fila = azar(14, 24);
        e.balas[b].columna = azar(0, 35);
        if (b == 0) e.balas[b].tipo = TipoBala::JUGADOR;
        else e.balas[b].tipo = TipoBala::ENEMIGA;
    }
}

// true si las dos listas de impactos son iguales
bool impactosIguales(Impacto a[], Impacto b[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        if (a[i].tipo != b[i].tipo) return false;
        if (a[i].indiceBala != b[i].indiceBala) return false;
        if (a[i].indiceObjetivo != b[i].indiceObjetivo) return false;
        if (a[i].celdaFila != b[i].celdaFila) return false;
        if (a[i].celdaColumna != b[i].celdaColumna) return false;
    }
    return true;
}

// pone los aliens al azar, algunos pegados a los bordes
void aliensAlAzar(EstadoJuego& e) {
    int base = azar(-2, 70);
    for (int a = 0; a < MAX_ALIENS; a++) {
        e.aliens[a].vivo = (azar(0, 3) != 0);
        e.aliens[a].fila = azar(3, 20);
        e.aliens[a].columna = base + azar(0, 10);
    }
    e.datos.nivel = azar(1, 8);
    e.datos.accMovAliens = azar(0, 500);
    if (azar(0, 1) == 0) e.datos.direccionAliens = 1;
    else e.datos.direccionAliens = -1;
}

// true si los aliens y los datos de movimiento son iguales
bool aliensIguales(EstadoJuego& a, EstadoJuego& b) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (a.aliens[i].fila != b.aliens[i].fila) return false;
        if (a.aliens[i].columna != b.aliens[i].columna) return false;
        if (a.aliens[i].vivo != b.aliens[i].vivo) return false;
    }
    if (a.datos.accMovAliens != b.datos.accMovAliens) return false;
    if (a.datos.direccionAliens != b.datos.direccionAliens) return false;
    if (a.datos.periodoAliens != b.datos.periodoAliens) return false;
    return true;
}

int main() {
    srand(2026);
    int casos = 100000;
    int errores = 0;

#ifdef ASM_balas
    int fallos = 0;
    for (int i = 0; i < casos; i++) {
        EstadoJuego cpp;
        balasAlAzar(cpp);
        EstadoJuego asmb = cpp;          // copia exacta
        int dt = azar(0, 100);

        LogicaFisica logica(&cpp);
        logica.moverBalas(dt);           // version C++
        moverBalasAsm(asmb.balas, dt);   // version ensamblador

        if (!balasIguales(cpp, asmb)) {
            if (fallos < 3) cout << "  moverBalas fallo en el caso " << i << endl;
            fallos++;
        }
    }
    if (fallos == 0) cout << "moverBalas: OK (" << casos << " casos)" << endl;
    else cout << "moverBalas: ERROR en " << fallos << " casos" << endl;
    errores = errores + fallos;
#endif

#ifdef ASM_colisiones
    int fallosC = 0;
    int totalImpactos = 0;
    for (int i = 0; i < casos; i++) {
        EstadoJuego e;
        estadoAlAzar(e);
        Impacto listaCpp[MAX_IMPACTOS];
        Impacto listaAsm[MAX_IMPACTOS];

        LogicaFisica logica(&e);
        int nCpp = logica.detectarColisiones(listaCpp);   // version C++
        int nAsm = detectarColisionesAsm(&e, listaAsm);   // version ensamblador
        totalImpactos = totalImpactos + nCpp;

        if (nCpp != nAsm || !impactosIguales(listaCpp, listaAsm, nCpp)) {
            if (fallosC < 3) cout << "  detectarColisiones fallo en el caso " << i
                                  << " (C++ " << nCpp << ", asm " << nAsm << ")" << endl;
            fallosC++;
        }
    }
    if (fallosC == 0) cout << "detectarColisiones: OK (" << casos << " casos, "
                           << totalImpactos << " impactos revisados)" << endl;
    else cout << "detectarColisiones: ERROR en " << fallosC << " casos" << endl;
    errores = errores + fallosC;
#endif

#ifdef ASM_aliens
    int fallosA = 0;
    for (int i = 0; i < casos; i++) {
        EstadoJuego cpp;
        aliensAlAzar(cpp);
        EstadoJuego asma = cpp;          // copia exacta
        int dt = azar(0, 200);

        LogicaFisica logicaCpp(&cpp);
        logicaCpp.moverAliens(dt);       // version C++

        LogicaFisica logicaAsm(&asma);
        logicaAsm.usarAsm = true;
        logicaAsm.pasoAliens(dt);        // version ensamblador (igual que en el juego)

        if (!aliensIguales(cpp, asma)) {
            if (fallosA < 3) cout << "  moverAliens fallo en el caso " << i << endl;
            fallosA++;
        }
    }
    if (fallosA == 0) cout << "moverAliens: OK (" << casos << " casos)" << endl;
    else cout << "moverAliens: ERROR en " << fallosA << " casos" << endl;
    errores = errores + fallosA;
#endif

    if (errores == 0) return 0;
    return 1;
}