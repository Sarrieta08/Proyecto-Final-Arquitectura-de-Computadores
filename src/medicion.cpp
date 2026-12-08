// medicion.cpp
// Programa de medicion para la tercera etapa del proyecto.
// No usa ncurses ni Temporizador. Ejecuta una secuencia fija,
// mide LogicaFisica y compara la version C++ con la version AA32.

#include <iostream>
#include <iomanip>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "LogicaFisica.h"

using namespace std;

const int CUADROS = 100000;
const int REPETICIONES = 5;
const int DT = 33;
const unsigned int SEMILLA = 2026;

using Reloj = chrono::steady_clock;

#ifndef SOLO_CPP
extern "C" {
    void moverBalasAsm(Bala* balas, int dt);
    int detectarColisionesAsm(EstadoJuego* estado, Impacto* lista);
    void moverAliensAsm(EstadoJuego* estado, int periodo, int dt);
}
#endif

struct Huella {
    unsigned long long codigo = 0;
    int puntaje = 0;
    int vidas = 0;
    int nivel = 0;
    int columnaNave = 0;
    int aliensVivos = 0;
    long long sumaPosAliens = 0;
    long long sumaPosBalas = 0;
};

struct Tiempos {
    double procesarAccion = 0;
    double moverAliens = 0;
    double disparoAlien = 0;
    double moverBalas = 0;
    double detectarColisiones = 0;
    double resolverImpactos = 0;
    double verificarCondiciones = 0;
    double total = 0;
    Huella huella;
};

double nanosegundos(Reloj::time_point inicio, Reloj::time_point fin) {
    return chrono::duration<double, nano>(fin - inicio).count();
}

Accion accionAutomatica(int cuadro) {
    if (cuadro % 15 == 0) {
        return Accion::DISPARAR;
    }

    int parte = cuadro % 160;

    if (parte < 70) {
        return Accion::DERECHA;
    }

    if (parte < 140) {
        return Accion::IZQUIERDA;
    }

    return Accion::NINGUNA;
}

void atenderEvento(EstadoJuego& estado, Evento evento) {
    if (evento == Evento::NIVEL_COMPLETADO) {
        estado.reiniciar(estado.datos.nivel + 1);
    } else if (evento == Evento::FIN_PARTIDA) {
        estado.reiniciar(1);
    }
}

void moverAliensMedido(LogicaFisica& logica, EstadoJuego& estado, int dt, bool usarAsm) {
#ifndef SOLO_CPP
    if (usarAsm) {
        int periodo = logica.calcularPeriodoAliens();
        estado.datos.periodoAliens = periodo;
        moverAliensAsm(&estado, periodo, dt);
        return;
    }
#endif

    logica.moverAliens(dt);
}

void moverBalasMedido(LogicaFisica& logica, EstadoJuego& estado, int dt, bool usarAsm) {
#ifndef SOLO_CPP
    if (usarAsm) {
        moverBalasAsm(estado.balas, dt);
        return;
    }
#endif

    logica.moverBalas(dt);
}

int detectarColisionesMedido(LogicaFisica& logica, EstadoJuego& estado,
                             Impacto lista[], bool usarAsm) {
#ifndef SOLO_CPP
    if (usarAsm) {
        return detectarColisionesAsm(&estado, lista);
    }
#endif

    return logica.detectarColisiones(lista);
}

void actualizarHuella(Huella& huella, const EstadoJuego& estado) {
    int vivos = 0;
    long long sumaAliens = 0;
    long long sumaBalas = 0;

    for (int i = 0; i < MAX_ALIENS; i++) {
        if (estado.aliens[i].vivo) {
            vivos++;
        }

        sumaAliens += estado.aliens[i].fila * 100
                    + estado.aliens[i].columna;
    }

    for (int i = 0; i < MAX_BALAS; i++) {
        if (estado.balas[i].activa) {
            sumaBalas += (i + 1) * 10000
                       + estado.balas[i].fila * 100
                       + estado.balas[i].columna;
        }
    }

    unsigned long long valor = 0;
    valor += (unsigned long long)(estado.datos.puntaje + 1) * 31ULL;
    valor += (unsigned long long)(estado.nave.columna + 1) * 37ULL;
    valor += (unsigned long long)(estado.nave.vidas + 1) * 41ULL;
    valor += (unsigned long long)(estado.datos.nivel + 1) * 43ULL;
    valor += (unsigned long long)(vivos + 1) * 47ULL;
    valor += (unsigned long long)(sumaAliens + 1) * 53ULL;
    valor += (unsigned long long)(sumaBalas + 1) * 59ULL;

    huella.codigo = huella.codigo * 131ULL + valor;
    huella.puntaje = estado.datos.puntaje;
    huella.vidas = estado.nave.vidas;
    huella.nivel = estado.datos.nivel;
    huella.columnaNave = estado.nave.columna;
    huella.aliensVivos = vivos;
    huella.sumaPosAliens = sumaAliens;
    huella.sumaPosBalas = sumaBalas;
}

Tiempos medirFunciones(bool usarAsm) {
    Tiempos tiempos;
    double llamadas = (double)CUADROS * REPETICIONES;

    for (int rep = 0; rep < REPETICIONES; rep++) {
        srand(SEMILLA);

        EstadoJuego estado;
        LogicaFisica logica(&estado);

        for (int cuadro = 0; cuadro < CUADROS; cuadro++) {
            Accion accion = accionAutomatica(cuadro);
            Impacto lista[MAX_IMPACTOS];
            int cantidad = 0;
            Evento evento;

            auto inicio = Reloj::now();
            logica.procesarAccion(accion, DT);
            auto fin = Reloj::now();
            tiempos.procesarAccion += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            moverAliensMedido(logica, estado, DT, usarAsm);
            fin = Reloj::now();
            tiempos.moverAliens += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            logica.disparoAlien(DT);
            fin = Reloj::now();
            tiempos.disparoAlien += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            moverBalasMedido(logica, estado, DT, usarAsm);
            fin = Reloj::now();
            tiempos.moverBalas += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            cantidad = detectarColisionesMedido(logica, estado, lista, usarAsm);
            fin = Reloj::now();
            tiempos.detectarColisiones += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            logica.resolverImpactos(lista, cantidad);
            fin = Reloj::now();
            tiempos.resolverImpactos += nanosegundos(inicio, fin);

            inicio = Reloj::now();
            evento = logica.verificarCondiciones();
            fin = Reloj::now();
            tiempos.verificarCondiciones += nanosegundos(inicio, fin);

            atenderEvento(estado, evento);
        }
    }

    tiempos.procesarAccion /= llamadas;
    tiempos.moverAliens /= llamadas;
    tiempos.disparoAlien /= llamadas;
    tiempos.moverBalas /= llamadas;
    tiempos.detectarColisiones /= llamadas;
    tiempos.resolverImpactos /= llamadas;
    tiempos.verificarCondiciones /= llamadas;

    return tiempos;
}

double medirTotal(bool usarAsm, Huella& huellaFinal) {
    double total = 0;
    double llamadas = (double)CUADROS * REPETICIONES;

    for (int rep = 0; rep < REPETICIONES; rep++) {
        srand(SEMILLA);

        EstadoJuego estado;
        LogicaFisica logica(&estado);
        Huella huellaRep;

        for (int cuadro = 0; cuadro < CUADROS; cuadro++) {
            Accion accion = accionAutomatica(cuadro);
            Impacto lista[MAX_IMPACTOS];

            auto inicio = Reloj::now();

            logica.procesarAccion(accion, DT);
            moverAliensMedido(logica, estado, DT, usarAsm);
            logica.disparoAlien(DT);
            moverBalasMedido(logica, estado, DT, usarAsm);

            int cantidad = detectarColisionesMedido(logica, estado, lista, usarAsm);
            logica.resolverImpactos(lista, cantidad);
            Evento evento = logica.verificarCondiciones();

            auto fin = Reloj::now();

            total += nanosegundos(inicio, fin);

            actualizarHuella(huellaRep, estado);
            atenderEvento(estado, evento);
        }

        huellaFinal = huellaRep;
    }

    return total / llamadas;
}

Tiempos ejecutarMedicion(bool usarAsm) {
    Tiempos tiempos = medirFunciones(usarAsm);
    tiempos.total = medirTotal(usarAsm, tiempos.huella);
    return tiempos;
}

double aMicrosegundos(double ns) {
    return ns / 1000.0;
}

void imprimirHuella(const Huella& h) {
    cout << "  codigo: " << h.codigo << endl;
    cout << "  puntaje: " << h.puntaje
         << "  vidas: " << h.vidas
         << "  nivel: " << h.nivel
         << "  columna nave: " << h.columnaNave << endl;
    cout << "  aliens vivos: " << h.aliensVivos
         << "  suma posiciones aliens: " << h.sumaPosAliens
         << "  suma posiciones balas: " << h.sumaPosBalas << endl;
}

bool huellasIguales(const Huella& a, const Huella& b) {
    return a.codigo == b.codigo
        && a.puntaje == b.puntaje
        && a.vidas == b.vidas
        && a.nivel == b.nivel
        && a.columnaNave == b.columnaNave
        && a.aliensVivos == b.aliensVivos
        && a.sumaPosAliens == b.sumaPosAliens
        && a.sumaPosBalas == b.sumaPosBalas;
}

void imprimirTiempos(const char* nombre, const Tiempos& t) {
    cout << endl;
    cout << "=== " << nombre << " ===" << endl;
    cout << fixed << setprecision(3);

    cout << "procesarAccion:       "
         << aMicrosegundos(t.procesarAccion) << " us/cuadro" << endl;
    cout << "moverAliens:          "
         << aMicrosegundos(t.moverAliens) << " us/cuadro" << endl;
    cout << "disparoAlien:         "
         << aMicrosegundos(t.disparoAlien) << " us/cuadro" << endl;
    cout << "moverBalas:           "
         << aMicrosegundos(t.moverBalas) << " us/cuadro" << endl;
    cout << "detectarColisiones:   "
         << aMicrosegundos(t.detectarColisiones) << " us/cuadro" << endl;
    cout << "resolverImpactos:     "
         << aMicrosegundos(t.resolverImpactos) << " us/cuadro" << endl;
    cout << "verificarCondiciones: "
         << aMicrosegundos(t.verificarCondiciones) << " us/cuadro" << endl;
    cout << "TOTAL del cuadro:     "
         << aMicrosegundos(t.total) << " us/cuadro" << endl;

    cout << "Huella:" << endl;
    imprimirHuella(t.huella);
}

void imprimirComparacion(const Tiempos& cpp, const Tiempos& asmb) {
    double tiempoMejorableCpp =
        cpp.moverAliens
        + cpp.moverBalas
        + cpp.detectarColisiones;

    double tiempoMejorableAsm =
        asmb.moverAliens
        + asmb.moverBalas
        + asmb.detectarColisiones;

    double tiempoFuncionesCpp =
        cpp.procesarAccion
        + cpp.moverAliens
        + cpp.disparoAlien
        + cpp.moverBalas
        + cpp.detectarColisiones
        + cpp.resolverImpactos
        + cpp.verificarCondiciones;

    double p = tiempoMejorableCpp / tiempoFuncionesCpp;
    double s = tiempoMejorableCpp / tiempoMejorableAsm;
    double sAmdahl = 1.0 / ((1.0 - p) + (p / s));
    double sMedida = cpp.total / asmb.total;
    double diferencia = fabs(sAmdahl - sMedida) / sAmdahl * 100.0;

    cout << endl;
    cout << "=== COMPARACION Y LEY DE AMDAHL ===" << endl;
    cout << fixed << setprecision(6);
    cout << "p = " << p
         << "  (" << p * 100.0 << "% del tiempo C++)" << endl;
    cout << "s = " << s << "x" << endl;
    cout << "S predicha por Amdahl = " << sAmdahl << "x" << endl;
    cout << "S medida              = " << sMedida << "x" << endl;
    cout << "Diferencia             = " << diferencia << "%" << endl;
    cout << "Huellas iguales        = "
         << (huellasIguales(cpp.huella, asmb.huella) ? "SI" : "NO") << endl;
}

int main(int argc, char* argv[]) {
    const char* modo = "ambos";

    if (argc >= 2) {
        modo = argv[1];
    }

    cout << "Medicion Etapa 3 - Space Invaders" << endl;
    cout << "Cuadros por repeticion: " << CUADROS << endl;
    cout << "Repeticiones: " << REPETICIONES << endl;
    cout << "Semilla: " << SEMILLA << endl;
    cout << "dt fijo: " << DT << " ms" << endl;
    cerr << endl;
    cerr << "Realizando mediciones..." << endl;
    cerr << "Esto puede tardar unos minutos, no cierre la ventana." << endl;

#ifdef SOLO_CPP
    if (strcmp(modo, "cpp") != 0) {
        cerr << "Esta compilacion es solo para probar C++." << endl;
        cerr << "Use: ./medicion-cpp cpp" << endl;
        return 1;
    }
#endif

    if (strcmp(modo, "cpp") == 0) {
        Tiempos cpp = ejecutarMedicion(false);
        imprimirTiempos("C++", cpp);
        return 0;
    }

#ifndef SOLO_CPP
    if (strcmp(modo, "asm") == 0) {
        Tiempos asmb = ejecutarMedicion(true);
        imprimirTiempos("ENSAMBLADOR", asmb);
        return 0;
    }

    if (strcmp(modo, "ambos") == 0) {
        Tiempos cpp = ejecutarMedicion(false);
        Tiempos asmb = ejecutarMedicion(true);

        imprimirTiempos("C++", cpp);
        imprimirTiempos("ENSAMBLADOR", asmb);
        imprimirComparacion(cpp, asmb);
        cerr << endl;
        cerr << "Mediciones terminadas. Resultados guardados en resultados.txt" << endl;

        if (!huellasIguales(cpp.huella, asmb.huella)) {
            cerr << endl;
            cerr << "ERROR: C++ y ensamblador no produjeron la misma partida." << endl;
            return 1;
        }

        return 0;
    }
#endif

    cerr << "Uso: ./medicion-O0 [cpp|asm|ambos]" << endl;
    return 1;
}
