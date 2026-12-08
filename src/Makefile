# Makefile - Space Invaders - Grupo 2, IC-3101 - Etapa 3
#
#   make                juego normal en C++
#   make run            compila y abre el juego normal
#   make verificar-asm  revisa que el ensamblador haga lo mismo que C++
#   make juego-asm      juego usando las funciones en ensamblador
#   make run-asm        compila y abre el juego con ensamblador
#   make medir          compila medicion.cpp, mide C++ contra ensamblador
#                       y guarda los resultados en resultados.txt
#   make clean          borra lo compilado

CXX   = g++
FLAGS = -std=c++17 -Wall
LIBS  = -lncurses

# Funciones en ensamblador que ya estan listas
ASM = balas colisiones aliens

# Compilador para ARM de 32 bits:
#   en la Raspberry (32 bits):  ARM = g++     y  CORRER =  (vacio)
#   en WSL:                     ARM = arm-linux-gnueabihf-g++ -static
#                               CORRER = qemu-arm
# OJO: en WSL las mediciones corren simuladas con qemu y los tiempos
# no sirven para el informe. Las mediciones finales van en la Raspberry.
ARM    = arm-linux-gnueabihf-g++ -static
CORRER = qemu-arm

ARCHIVOS_ASM = $(addsuffix .s,$(ASM))
DEFINES_ASM  = $(addprefix -DASM_,$(ASM))

all: juego

# ---------------- juego ----------------
juego: main.cpp *.h
	$(CXX) $(FLAGS) main.cpp -o juego $(LIBS)

run: juego
	./juego

juego-asm: main.cpp *.h $(ARCHIVOS_ASM) offsets.inc
	$(ARM) $(FLAGS) -marm -DASM_ACTIVO $(DEFINES_ASM) main.cpp $(ARCHIVOS_ASM) -o juego-asm $(LIBS)

run-asm: juego-asm
	$(CORRER) ./juego-asm

# ---------------- verificacion ----------------
verificar-asm: verificar_asm.cpp *.h $(ARCHIVOS_ASM) offsets.inc
	$(ARM) $(FLAGS) -marm $(DEFINES_ASM) verificar_asm.cpp $(ARCHIVOS_ASM) -o verificar-asm
	$(CORRER) ./verificar-asm

# ---------------- medicion ----------------
# Se compila igual que en la Etapa 2 (sin -O), para comparar C++ contra ensamblador
medicion: medicion.cpp *.h $(ARCHIVOS_ASM) offsets.inc
	$(ARM) $(FLAGS) -marm medicion.cpp $(ARCHIVOS_ASM) -o medicion

medir: medicion
	$(CORRER) ./medicion ambos | tee resultados.txt

clean:
	rm -f juego juego-asm verificar-asm medicion resultados.txt

.PHONY: all run run-asm verificar-asm medir clean