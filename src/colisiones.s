@ colisiones.s
@ int detectarColisionesAsm(EstadoJuego* estado, Impacto* lista)
@ Hace lo mismo que detectarColisiones() de LogicaFisica.h y en el mismo orden.
@
@ Registros que uso todo el tiempo
@   r4 = estado      r5 = lista      r6 = cantidad de impactos
@ Registros de los ciclos
@   r7, r8, r9, r10, r11  (cambian segun la parte)
@ Registros de trabajo
@   r0, r1, r2, r3, r12
@
@ Como el alien mide 1 de alto y 3 de ancho y la bala o la celda miden 1x1,
@ "chocan" quiere decir  misma fila  y  alien.col <= col <= alien.col + 2

.include "offsets.inc"
.text
.global detectarColisionesAsm

detectarColisionesAsm:
    push {r4-r11, lr}
    mov r4, r0              @ r4 = estado
    mov r5, r1              @ r5 = lista
    mov r6, #0              @ cantidad = 0

@ ---------------- PARTE 1: las balas ----------------
    mov r7, #0                      @ b = 0
    add r8, r4, #EST_BALAS          @ r8 = &estado->balas[0]
ciclo_balas:
    ldrb r0, [r8, #BALA_ACTIVA]
    cmp r0, #0
    beq siguiente_bala              @ bala apagada, sigo con la otra
    ldr r9, [r8, #BALA_FILA]        @ r9 = filaBala
    ldr r10, [r8, #BALA_COLUMNA]    @ r10 = colBala

    ldr r0, [r8, #BALA_TIPO]
    cmp r0, #TB_JUGADOR
    bne bala_enemiga

@ --- bala del jugador contra los aliens ---
    mov r11, #0                     @ a = 0
ciclo_aliens_bala:
    mov r0, #ALIEN_TAM
    mul r1, r11, r0
    add r1, r1, r4
    add r1, r1, #EST_ALIENS         @ r1 = &estado->aliens[a]
    ldrb r0, [r1, #ALIEN_VIVO]
    cmp r0, #0
    beq siguiente_alien_bala
    ldr r0, [r1, #ALIEN_FILA]
    cmp r9, r0                      @ misma fila?
    bne siguiente_alien_bala
    ldr r0, [r1, #ALIEN_COLUMNA]
    cmp r10, r0                     @ colBala < alien.col -> no choca
    blt siguiente_alien_bala
    add r0, r0, #2
    cmp r10, r0                     @ colBala > alien.col + 2 -> no choca
    bgt siguiente_alien_bala
    mov r0, #TI_BALA_ALIEN
    mov r1, r7                      @ bala = b
    mov r2, r11                     @ objetivo = a
    mov r3, #-1
    mov r12, #-1
    bl agregar
siguiente_alien_bala:
    add r11, r11, #1
    cmp r11, #MAX_ALIENS
    blt ciclo_aliens_bala
    b barreras_bala

@ --- bala enemiga contra la nave ---
bala_enemiga:
    @ no choca si  colBala + 1 <= nave.col
    ldr r0, [r4, #NAVE_COLUMNA]
    add r1, r10, #1
    cmp r1, r0
    ble barreras_bala
    @ no choca si  nave.col + nave.ancho <= colBala
    ldr r1, [r4, #NAVE_ANCHO]
    add r1, r0, r1
    cmp r1, r10
    ble barreras_bala
    @ no choca si  filaBala + 1 <= nave.fila
    ldr r0, [r4, #NAVE_FILA]
    add r1, r9, #1
    cmp r1, r0
    ble barreras_bala
    @ no choca si  nave.fila + nave.alto <= filaBala
    ldr r1, [r4, #NAVE_ALTO]
    add r1, r0, r1
    cmp r1, r9
    ble barreras_bala
    mov r0, #TI_BALA_NAVE
    mov r1, r7
    mov r2, #-1
    mov r3, #-1
    mov r12, #-1
    bl agregar

@ --- cualquier bala contra las barreras ---
barreras_bala:
    mov r11, #0                     @ r = 0
ciclo_barreras_bala:
    mov r0, #BARRERA_TAM
    mul r1, r11, r0
    add r1, r1, r4
    add r1, r1, #EST_BARRERAS       @ r1 = &estado->barreras[r]
    ldr r0, [r1, #BARRERA_FILA]
    sub r2, r9, r0                  @ r2 = cf = filaBala - barrera.fila
    ldr r0, [r1, #BARRERA_COLUMNA]
    sub r3, r10, r0                 @ r3 = cc = colBala - barrera.col
    cmp r2, #0
    blt siguiente_barrera_bala
    cmp r2, #ALTO_BARRERA
    bge siguiente_barrera_bala
    cmp r3, #0
    blt siguiente_barrera_bala
    cmp r3, #ANCHO_BARRERA
    bge siguiente_barrera_bala
    @ celda = barrera + 8 + (cf*7 + cc)*4
    mov r0, #ANCHO_BARRERA
    mul r12, r2, r0
    add r12, r12, r3
    mov r12, r12, lsl #2
    add r12, r12, r1
    ldr r0, [r12, #BARRERA_CELDAS]
    cmp r0, #0
    ble siguiente_barrera_bala
    mov r12, r3                     @ celdaColumna = cc
    mov r3, r2                      @ celdaFila = cf
    mov r0, #TI_BALA_BARRERA
    mov r1, r7                      @ bala = b
    mov r2, r11                     @ objetivo = r
    bl agregar
siguiente_barrera_bala:
    add r11, r11, #1
    cmp r11, #MAX_BARRERAS
    blt ciclo_barreras_bala

siguiente_bala:
    add r8, r8, #BALA_TAM
    add r7, r7, #1
    cmp r7, #MAX_BALAS
    blt ciclo_balas

@ ---------------- PARTE 2: los aliens ----------------
    mov r9, #0                      @ invasion = false
    mov r7, #0                      @ a = 0
    add r8, r4, #EST_ALIENS         @ r8 = &estado->aliens[0]
ciclo_aliens:
    ldrb r0, [r8, #ALIEN_VIVO]
    cmp r0, #0
    beq siguiente_alien

    mov r10, #0                     @ r = 0
ciclo_barreras:
    mov r0, #BARRERA_TAM
    mul r11, r10, r0
    add r11, r11, r4
    add r11, r11, #EST_BARRERAS     @ r11 = &estado->barreras[r]
    mov r3, #0                      @ cf = 0
ciclo_cf:
    mov r12, #0                     @ cc = 0
ciclo_cc:
    @ celda = barrera + 8 + (cf*7 + cc)*4
    mov r0, #ANCHO_BARRERA
    mul r1, r3, r0
    add r1, r1, r12
    mov r1, r1, lsl #2
    add r1, r1, r11
    ldr r0, [r1, #BARRERA_CELDAS]
    cmp r0, #0
    ble siguiente_cc
    @ filaCelda = barrera.fila + cf   tiene que ser igual a alien.fila
    ldr r0, [r11, #BARRERA_FILA]
    add r0, r0, r3
    ldr r1, [r8, #ALIEN_FILA]
    cmp r0, r1
    bne siguiente_cc
    @ colCelda = barrera.col + cc   tiene que estar entre alien.col y alien.col + 2
    ldr r0, [r11, #BARRERA_COLUMNA]
    add r0, r0, r12
    ldr r1, [r8, #ALIEN_COLUMNA]
    cmp r0, r1
    blt siguiente_cc
    add r1, r1, #2
    cmp r0, r1
    bgt siguiente_cc
    mov r0, #TI_ALIEN_BARRERA
    mov r1, #-1                     @ no hay bala
    mov r2, r10                     @ objetivo = r
    bl agregar                      @ r3 = cf y r12 = cc ya estan listos
siguiente_cc:
    add r12, r12, #1
    cmp r12, #ANCHO_BARRERA
    blt ciclo_cc
    add r3, r3, #1
    cmp r3, #ALTO_BARRERA
    blt ciclo_cf
    add r10, r10, #1
    cmp r10, #MAX_BARRERAS
    blt ciclo_barreras

    @ el alien llego a la fila de la nave?
    ldr r0, [r8, #ALIEN_FILA]
    cmp r0, #FILA_NAVE
    blt siguiente_alien
    mov r9, #1                      @ invasion = true
siguiente_alien:
    add r8, r8, #ALIEN_TAM
    add r7, r7, #1
    cmp r7, #MAX_ALIENS
    blt ciclo_aliens

    cmp r9, #0
    beq terminar
    mov r0, #TI_INVASION
    mov r1, #-1
    mov r2, #-1
    mov r3, #-1
    mov r12, #-1
    bl agregar

terminar:
    mov r0, r6                      @ devuelvo la cantidad
    pop {r4-r11, pc}

@ ---------------- agregar ----------------
@ Agrega un impacto a la lista si todavia cabe.
@   r0 = tipo  r1 = bala  r2 = objetivo  r3 = celdaFila  r12 = celdaColumna
@ No cambia r0, r1, r2, r3 ni r12.
agregar:
    cmp r6, #MAX_IMPACTOS
    bge fin_agregar                 @ la lista esta llena
    push {r7, r8}
    mov r7, #IMPACTO_TAM
    mul r8, r6, r7
    add r8, r8, r5                  @ r8 = &lista[cantidad]
    str r0, [r8, #IMPACTO_TIPO]
    str r1, [r8, #IMPACTO_BALA]
    str r2, [r8, #IMPACTO_OBJETIVO]
    str r3, [r8, #IMPACTO_CFILA]
    str r12, [r8, #IMPACTO_CCOLUMNA]
    add r6, r6, #1                  @ cantidad = cantidad + 1
    pop {r7, r8}
fin_agregar:
    bx lr

.section .note.GNU-stack,"",%progbits