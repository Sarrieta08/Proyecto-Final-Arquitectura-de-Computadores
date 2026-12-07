@ aliens.s
@ void moverAliensAsm(EstadoJuego* estado, int periodo, int dt)
@ Hace lo mismo que moverAliens() de LogicaFisica.h.
@ El periodo ya viene calculado desde C++ (calcularPeriodoAliens).
@
@   r4 = estado     r5 = colMin     r6 = colMax     r7 = vivos
@   r8 = paso       r9 = tocaBorde  r10 = contador del ciclo
@   r11 = direccion de los aliens
@   r0, r1, r2, r3 = trabajo

.include "offsets.inc"
.text
.global moverAliensAsm

moverAliensAsm:
    push {r4-r11, lr}
    mov r4, r0                      @ r4 = estado

@ ---- acumulador += dt ----
    ldr r3, [r4, #EST_DATOS + DATOS_ACC_MOV_ALIENS]
    add r3, r3, r2
    cmp r3, r1                      @ acumulador < periodo -> todavia no se mueven
    blt guardar_y_salir
    mov r3, #0                      @ ya toca moverse, acumulador = 0
    str r3, [r4, #EST_DATOS + DATOS_ACC_MOV_ALIENS]

@ ---- buscar colMin, colMax y contar los vivos ----
    mov r5, #COLUMNA_MAX            @ colMin = 79
    mov r6, #COLUMNA_MIN            @ colMax = 0
    mov r7, #0                      @ vivos = 0
    add r0, r4, #EST_ALIENS         @ r0 = &estado->aliens[0]
    mov r10, #MAX_ALIENS
ciclo_buscar:
    ldrb r1, [r0, #ALIEN_VIVO]
    cmp r1, #0
    beq siguiente_buscar
    add r7, r7, #1                  @ vivos++
    ldr r1, [r0, #ALIEN_COLUMNA]
    cmp r1, r5
    bge no_es_menor
    mov r5, r1                      @ colMin = columna
no_es_menor:
    add r1, r1, #ANCHO_ALIEN - 1    @ derecha = columna + 2
    cmp r1, r6
    ble siguiente_buscar
    mov r6, r1                      @ colMax = derecha
siguiente_buscar:
    add r0, r0, #ALIEN_TAM
    sub r10, r10, #1
    cmp r10, #0
    bne ciclo_buscar

    cmp r7, #0                      @ no hay aliens vivos
    beq salir

@ ---- paso = direccion * DESPLAZAMIENTO_ALIEN ----
    ldr r11, [r4, #EST_DATOS + DATOS_DIR_ALIENS]
    mov r1, #DESPLAZAMIENTO_ALIEN
    mul r8, r11, r1

@ ---- toca algun borde? ----
    mov r9, #0                      @ tocaBorde = false
    add r1, r6, r8
    cmp r1, #COLUMNA_MAX            @ colMax + paso > 79
    ble revisar_izquierda
    mov r9, #1
revisar_izquierda:
    add r1, r5, r8
    cmp r1, #COLUMNA_MIN            @ colMin + paso < 0
    bge mover_todos
    mov r9, #1

@ ---- mover todos los aliens (vivos y muertos, igual que en C++) ----
mover_todos:
    add r0, r4, #EST_ALIENS
    mov r10, #MAX_ALIENS
ciclo_mover:
    cmp r9, #0
    beq mover_de_lado
    ldr r1, [r0, #ALIEN_FILA]       @ toca borde: bajan una fila
    add r1, r1, #BAJADA_ALIEN
    str r1, [r0, #ALIEN_FILA]
    b siguiente_mover
mover_de_lado:
    ldr r1, [r0, #ALIEN_COLUMNA]    @ no toca borde: se mueven de lado
    add r1, r1, r8
    str r1, [r0, #ALIEN_COLUMNA]
siguiente_mover:
    add r0, r0, #ALIEN_TAM
    sub r10, r10, #1
    cmp r10, #0
    bne ciclo_mover

@ ---- si toco borde, cambia la direccion ----
    cmp r9, #0
    beq salir
    rsb r11, r11, #0                @ direccion = 0 - direccion
    str r11, [r4, #EST_DATOS + DATOS_DIR_ALIENS]
    b salir

guardar_y_salir:
    str r3, [r4, #EST_DATOS + DATOS_ACC_MOV_ALIENS]
salir:
    pop {r4-r11, pc}

.section .note.GNU-stack,"",%progbits