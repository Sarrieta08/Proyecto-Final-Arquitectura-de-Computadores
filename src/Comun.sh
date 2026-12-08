# comun.sh
# Lo usan los otros scripts. Revisa en que computadora estamos
# y escoge el compilador para ARM de 32 bits (AA32).

cd "$(dirname "$0")"

MAQUINA=$(uname -m)

if [ "$MAQUINA" = "armv7l" ]; then
    # Raspberry con sistema de 32 bits: g++ ya genera AA32
    ARM="g++"
    CORRER=""
    echo "Raspberry Pi de 32 bits (armv7l)"
elif [ "$MAQUINA" = "aarch64" ]; then
    # Raspberry con sistema de 64 bits: compilador de 32 bits,
    # pero corre directo en el procesador (sin qemu)
    ARM="arm-linux-gnueabihf-g++ -static"
    CORRER=""
    echo "Raspberry Pi de 64 bits (aarch64), compilando para AA32"
else
    # Computadora normal (Linux o WSL): se compila para ARM y se simula con qemu
    ARM="arm-linux-gnueabihf-g++ -static"
    CORRER="qemu-arm-static"
    echo "Computadora $MAQUINA, el ensamblador corre simulado con qemu"
fi
echo ""

pausa() {
    echo ""
    read -p "Presiona Enter para salir..." nada
}