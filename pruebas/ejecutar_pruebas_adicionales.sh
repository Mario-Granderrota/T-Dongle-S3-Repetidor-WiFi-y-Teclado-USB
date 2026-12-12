#!/usr/bin/env bash
set -euo pipefail
E=$(cd -- "$(dirname -- "$0")" && pwd)
P=$(cd -- "$1" && pwd)
PB="${PUREBASIC_HOME:?Define PUREBASIC_HOME}/compilers/pbcompilerc"
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
cp -a "$P/cliente_purebasic" "$B/cliente"
cp "$E/red_multinterfaz/"*.pb "$B/cliente/"
cd "$B/cliente"
sed '/^Define aplicacion.AplicacionEstado/,$d' TDongle.pb > prueba_ayuda.pb
cat "$E/prueba_ayuda.inc" >> prueba_ayuda.pb
"$PB" prueba_ayuda.pb -t -cl -s qt -o "$B/ayuda"
xvfb-run -a timeout 20 "$B/ayuda"
SRC="$P/TDongle_Central/src"
g++ -std=c++17 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$SRC" -I"$SRC/librerias/salvapantallas" "$E/prueba_ojos_familia.cpp" -o "$B/ojos"
"$B/ojos"
cc -shared -fPIC -Wall -Wextra -Werror "$E/red_multinterfaz/iphelper.c" -o "$B/iphelper.so"
"$PB" prueba_origen.pb -cl -t -o "$B/origen"
TD_IPHELPER_DOBLE="$B/iphelper.so" "$B/origen"
"$PB" prueba_enlace_fijado.pb -cl -t -o "$B/enlace"
# Proporcionar una IPv4 privada real del host, no una direccion del usuario.
IP="${TD_IP_PRUEBA:?Define TD_IP_PRUEBA con una IPv4 privada local del host}"
python3 "$E/red_multinterfaz/ejecutar_enlace.py" "$B/enlace" "$IP"
