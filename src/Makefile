# Makefile - Space Invaders - Grupo 2, IC-3101 - Etapa 3
#
#   make                juego normal en C++
#   make run            compila y abre el juego normal
#   make verificar-asm  revisa que el ensamblador haga lo mismo que C++
#   make juego-asm      juego usando las funciones en ensamblador
#   make run-asm        compila y abre el juego con ensamblador
#   make medir          compila medicion.cpp (-O0 y -O2), mide C++ contra
#                       ensamblador y guarda resultados_O0.txt y resultados_O2.txt
#   make clean          borra lo compilado

CXX   = g++
FLAGS = -std=c++17 -Wall
LIBS  = -lncurses

# Funciones en ensamblador que ya estan listas
ASM = balas colisiones aliens

# Compilador para ARM de 32 bits:
#   en la Raspberry (32 bits):  ARM = g++     y  CORRER =  (vacio)
#   en WSL:                     ARM = arm-linux-gnueabihf-g++ -static
#                               CORRER = qemu-arm-static
# OJO: en WSL las mediciones corren simuladas con qemu y los tiempos
# no sirven para el informe. Las mediciones finales van en la Raspberry.
ARM    = arm-linux-gnueabihf-g++ -static
CORRER = qemu-arm-static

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
medicion-O0: medicion.cpp *.h $(ARCHIVOS_ASM) offsets.inc
	$(ARM) $(FLAGS) -marm -O0 medicion.cpp $(ARCHIVOS_ASM) -o medicion-O0

medicion-O2: medicion.cpp *.h $(ARCHIVOS_ASM) offsets.inc
	$(ARM) $(FLAGS) -marm -O2 medicion.cpp $(ARCHIVOS_ASM) -o medicion-O2

medir-O0: medicion-O0
	$(CORRER) ./medicion-O0 ambos | tee resultados_O0.txt

medir-O2: medicion-O2
	$(CORRER) ./medicion-O2 ambos | tee resultados_O2.txt

medir: medir-O0 medir-O2

clean:
	rm -f juego juego-asm verificar-asm medicion-O0 medicion-O2 resultados_O0.txt resultados_O2.txt

.PHONY: all run run-asm verificar-asm medir medir-O0 medir-O2 clean