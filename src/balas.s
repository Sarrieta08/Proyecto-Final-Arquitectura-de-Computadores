@ balas.s
@ void moverBalasAsm(Bala* balas, int dt)
@ Hace lo mismo que moverBalas() de LogicaFisica.h
@
@ r0 = direccion de la bala que estoy revisando
@ r1 = dt
@ r2 = cuantas balas faltan
@ r3 = activa
@ r4 = acumulador
@ r5 = periodo
@ r6 = fila
@ r7 = direccion

.include "offsets.inc"

.text
.global moverBalasAsm

moverBalasAsm:
    push {r4-r7, lr}             @ guardo r4 a r7 porque los voy a usar

    mov r2, #MAX_BALAS           @ son 4 balas

ciclo_balas:
    @ si la bala no esta activa, paso a la siguiente
    ldrb r3, [r0, #BALA_ACTIVA]  @ ldrb porque activa es bool (1 byte)
    cmp r3, #0
    beq siguiente_bala

    @ acumulador = acumulador + dt
    ldr r4, [r0, #BALA_ACUMULADOR]
    add r4, r4, r1

    @ si acumulador >= periodo, la bala avanza
    ldr r5, [r0, #BALA_PERIODO]
    cmp r4, r5
    blt guardar_acumulador       @ si es menor, no avanza

    ldr r6, [r0, #BALA_FILA]
    ldr r7, [r0, #BALA_DIRECCION]
    add r6, r6, r7               @ fila = fila + direccion
    str r6, [r0, #BALA_FILA]
    mov r4, #0                   @ acumulador = 0

guardar_acumulador:
    str r4, [r0, #BALA_ACUMULADOR]

    @ si se salio de la pantalla, se apaga
    ldr r6, [r0, #BALA_FILA]
    cmp r6, #FILA_LIMITE_SUP
    blt apagar_bala              @ se salio por arriba
    cmp r6, #FILA_LIMITE_INF
    bgt apagar_bala              @ se salio por abajo
    b siguiente_bala

apagar_bala:
    mov r3, #0
    strb r3, [r0, #BALA_ACTIVA]  @ activa = false

siguiente_bala:
    add r0, r0, #BALA_TAM        @ la siguiente bala esta 28 bytes despues
    sub r2, r2, #1               @ falta una bala menos
    cmp r2, #0
    bne ciclo_balas              @ si faltan balas, repito

    pop {r4-r7, pc}              @ devuelvo r4 a r7 y regreso a C++

@ esta linea solo quita una advertencia del compilador
.section .note.GNU-stack,"",%progbits