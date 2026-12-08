#!/bin/bash
# instalar.sh - instala lo necesario para compilar (se corre una sola vez)
cd "$(dirname "$0")"
MAQUINA=$(uname -m)
sudo apt update

if [ "$MAQUINA" = "armv7l" ]; then
    sudo apt install -y g++ make libncurses-dev
elif [ "$MAQUINA" = "aarch64" ]; then
    sudo dpkg --add-architecture armhf
    sudo apt update
    sudo apt install -y g++ make libncurses-dev g++-arm-linux-gnueabihf libncurses-dev:armhf
else
    sudo apt install -y g++ make libncurses-dev g++-arm-linux-gnueabihf qemu-user-static
fi

chmod +x *.sh
echo ""
echo "Listo. Ya puedes usar jugar.sh, jugar-asm.sh, verificar.sh y medir.sh"
read -p "Presiona Enter para salir..." nada