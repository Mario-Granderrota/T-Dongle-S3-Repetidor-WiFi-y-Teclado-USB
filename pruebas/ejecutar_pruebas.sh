#!/usr/bin/env bash
set -euo pipefail
# Uso: PUREBASIC_HOME=/ruta/purebasic_demo bash ejecutar_pruebas.sh /ruta/T-Dongle-S3-Repetidor-WiFi-y-Teclado-USB
# Requisitos host: g++ C++17, OpenSSL de desarrollo, PureBasic C/Qt, Python 3 con Pillow, Xvfb.
# Si es necesario, LIBRARY_PATH debe resolver las bibliotecas Qt5 de desarrollo.
E=$(cd -- "$(dirname -- "$0")" && pwd)
P=$(cd -- "$1" && pwd)
SRC="$P/TDongle_Central/src"
PB="${PUREBASIC_HOME:?Define PUREBASIC_HOME}/compilers/pbcompilerc"
B=$(mktemp -d)
trap 'rm -rf "$B"' EXIT
cp -a "$P/cliente_purebasic" "$B/cliente"
cp "$E/prueba_historias.pb" "$E/regresion/prueba_rutas.pb" "$E/prueba_wlan.pb" "$E/regresion/seguridad/prueba_seguridad.pb" "$B/cliente/"
mkdir -p "$B/fondos" "$B/fotogramas"
cd "$B/cliente"
"$PB" TDongle.pb -k -t -s qt
"$PB" TDongle.pb -t -s qt -o "$B/ejecutable"
code=0; xvfb-run -a timeout 4 "$B/ejecutable" || code=$?
test "$code" -eq 124
sed '/^Define aplicacion.AplicacionEstado/,$d' TDongle.pb > prueba_brillo.pb
cat "$E/prueba_brillo_pb.inc" >> prueba_brillo.pb
"$PB" prueba_brillo.pb -t -cl -s qt -o "$B/brillo_pb"
xvfb-run -a timeout 20 "$B/brillo_pb"
"$PB" prueba_historias.pb -cl -t -s qt -o "$B/historias_pb"
xvfb-run -a "$B/historias_pb" "$B/fondos"
"$PB" prueba_rutas.pb -cl -t -o "$B/rutas"
python3 "$E/regresion/ejecutar_udp.py" "$B/rutas"
cc -shared -fPIC -Wall -Wextra -Werror "$E/dobles/wlan.c" -o "$B/wlan.so"
"$PB" prueba_wlan.pb -cl -t -o "$B/wlan"
TD_WLAN_DOBLE="$B/wlan.so" "$B/wlan"
"$PB" prueba_seguridad.pb -cl -t -o "$B/seguridad"
"$B/seguridad"
cd "$B"
C=(g++ -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$SRC")
for t in historias navidad; do
  "${C[@]}" -I"$E/dobles" "$E/prueba_$t.cpp" -lcrypto -o "$B/$t"
done
"$B/historias" "$B/fondos" "$B/fotogramas"
python3 "$E/ComprobarVistas.py" "$B/fondos" "$B/fotogramas"
"${C[@]}" "$P/herramientas/GenerarVistas.cpp" -o "$B/generar_vistas"
"$B/generar_vistas" "$B/VistaFamilia.rgb565" "$B/VistaOjo.rgb565"
for f in VistaFamilia.rgb565 VistaOjo.rgb565; do
  cmp "$B/$f" "$P/cliente_purebasic/hardware/salvapantallas/recursos/$f"
done
echo 'OK recursos graficos reproducidos byte a byte.'
"${C[@]}" -I"$E/dobles" "$E/regresion/seguridad/prueba_vinculo.cpp" -lcrypto -o "$B/vinculo"
"$B/vinculo"
"${C[@]}" -I"$E/dobles" "$E/regresion/seguridad/prueba_monitor.cpp" "$SRC/aplicacion/MonitorWifi.cpp" "$SRC/hardware/ServidorTcp.cpp" -o "$B/monitor"
timeout 10 "$B/monitor"
"${C[@]}" -I"$E/dobles" "$E/regresion/seguridad/prueba_descubrimiento.cpp" -o "$B/descubrimiento"
"$B/descubrimiento"
"$B/navidad"
"${C[@]}" "$E/prueba_brillo.cpp" -o "$B/brillo"
"$B/brillo"
"${C[@]}" -I"$E/dobles_pwm" "$E/prueba_pwm.cpp" -o "$B/pwm"
"$B/pwm"
for t in potencia reposo; do
  "${C[@]}" "$E/regresion/prueba_$t.cpp" -o "$B/$t"
  "$B/$t"
done
cp "$SRC/aplicacion/AplicacionEnergia.cpp" "$SRC/aplicacion/Aplicacion.cpp" "$B/"
for t in energia energia_reposo; do
  "${C[@]}" -I"$E/regresion/dobles_energia" "$E/regresion/prueba_$t.cpp" "$B/AplicacionEnergia.cpp" -o "$B/$t"
  "$B/$t"
done
"${C[@]}" -I"$E/regresion/dobles_boot" "$E/regresion/prueba_boot.cpp" "$B/Aplicacion.cpp" -o "$B/boot"
"$B/boot"
"${C[@]}" "$E/prueba_ojo.cpp" -o "$B/ojo"
"$B/ojo"
echo "OK: bateria completa de host. No acredita hardware ni Windows."
