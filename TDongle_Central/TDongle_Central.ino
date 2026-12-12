// T-Dongle, version 0. Firmware modular para LilyGO T-Dongle S3.
// Abre este .ino manteniendo ConfiguracionFirmware.h, partitions.csv y src.
// Arduino ESP32 4.0.0; ESP32S3 Dev Module, 16 MB, QIO 80 MHz, CPU 80 MHz.
// Particiones: Custom. USB: TinyUSB. CDC/MSC/DFU y PSRAM desactivados.
// No borrar toda la flash: el perfil WiFi se conserva en NVS.
// El cliente y el firmware deben ser de la misma version. Instrucciones en ../LEEME.txt.
// Avisos de las bibliotecas incluidas: AVISOS_TERCEROS.txt.
// Tres capas: hardware, librerias y aplicacion; ejecucion cooperativa.
// Entrada minima. La aplicacion posee el estado y los eventos.
#include "src/hardware/Arranque.h"
void setup(){iniciarRepetidor();}
void loop(){pasoRepetidor();}
