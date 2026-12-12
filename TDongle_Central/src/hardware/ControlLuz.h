#ifndef CONTROL_LUZ_H
#define CONTROL_LUZ_H
#include <Arduino.h>
#include "../terceros/Adafruit_DotStar/Adafruit_DotStar.h"

class ControlLuz {
public:
    static void inicializar();
    static void mostrarColor(uint32_t color);
    static void cambiarColorPorNombre(const String& color);
    static uint32_t obtenerColorPorNombre(const String& color);
    static void configurarLuzFondo(bool encendido);
private:
    static Adafruit_DotStar strip;
    static bool inicializada;
    ControlLuz() = delete;
};
#endif
