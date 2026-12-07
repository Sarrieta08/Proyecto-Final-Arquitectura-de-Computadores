@ offsets.inc
@ Aqui estan los numeros que se usan en ensamblador.

@ Bala: mide 28 bytes
.equ BALA_FILA,       0
.equ BALA_COLUMNA,    4
.equ BALA_DIRECCION,  8
.equ BALA_ACTIVA,     12    @ es bool, mide 1 byte
.equ BALA_ACUMULADOR, 16
.equ BALA_PERIODO,    20
.equ BALA_TIPO,       24    @ 0 = jugador, 1 = enemiga
.equ BALA_TAM,        28

@ Alien: mide 16 bytes
.equ ALIEN_FILA,      0
.equ ALIEN_COLUMNA,   4
.equ ALIEN_VIVO,      8     @ es bool, mide 1 byte
.equ ALIEN_PUNTOS,    12
.equ ALIEN_TAM,       16

@ Nave
.equ NAVE_FILA,       0
.equ NAVE_COLUMNA,    4
.equ NAVE_ANCHO,      8
.equ NAVE_ALTO,       12

@ Barrera: mide 92 bytes
.equ BARRERA_FILA,    0
.equ BARRERA_COLUMNA, 4
.equ BARRERA_CELDAS,  8     @ celdas[3][7], cada celda es un int de 4 bytes
.equ BARRERA_TAM,     92

@ DatosPartida
.equ DATOS_ACC_MOV_ALIENS, 12
.equ DATOS_DIR_ALIENS,     28

@ Impacto: mide 20 bytes
.equ IMPACTO_TIPO,     0
.equ IMPACTO_BALA,     4
.equ IMPACTO_OBJETIVO, 8
.equ IMPACTO_CFILA,    12
.equ IMPACTO_CCOLUMNA, 16
.equ IMPACTO_TAM,      20

@ Donde empieza cada cosa dentro de EstadoJuego
.equ EST_NAVE,     0
.equ EST_ALIENS,   24
.equ EST_BALAS,    904
.equ EST_BARRERAS, 1016
.equ EST_DATOS,    1384

@ Numeros de Util.h
.equ MAX_ALIENS,      55
.equ MAX_BALAS,       4
.equ MAX_BARRERAS,    4
.equ ALTO_BARRERA,    3
.equ ANCHO_BARRERA,   7
.equ ANCHO_ALIEN,     3
.equ FILA_NAVE,       22
.equ FILA_LIMITE_SUP, 1
.equ FILA_LIMITE_INF, 23
.equ COLUMNA_MAX,     79
.equ MAX_IMPACTOS,    63

@ Tipos de bala (enum TipoBala de Util.h)
.equ TB_JUGADOR, 0
.equ TB_ENEMIGA, 1

@ Tipos de impacto (enum TipoImpacto de Util.h)
.equ TI_BALA_ALIEN,    0
.equ TI_BALA_NAVE,     1
.equ TI_BALA_BARRERA,  2
.equ TI_ALIEN_BARRERA, 3
.equ TI_INVASION,      4

@ Movimiento de los aliens (Util.h)
.equ COLUMNA_MIN,          0
.equ DESPLAZAMIENTO_ALIEN, 1
.equ BAJADA_ALIEN,         1