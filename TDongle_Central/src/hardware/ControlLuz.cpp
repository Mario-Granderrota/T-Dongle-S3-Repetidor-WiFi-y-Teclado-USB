#include "ControlLuz.h"
#include "Equipo.h"
#include "Pantalla.h"

Adafruit_DotStar ControlLuz::strip(Equipo::NUM_LEDS, Equipo::PIN_LED_DATA,
    Equipo::PIN_LED_CLK, DOTSTAR_BGR);
bool ControlLuz::inicializada = false;

void ControlLuz::inicializar() {
    if (inicializada) return;
    strip.begin();
    // Iluminacion entrega ya los canales limitados a 0..12, sin doble escala.
    strip.setBrightness(255);
    strip.setPixelColor(0, uint32_t(0));
    strip.show();
    inicializada = true;
}

void ControlLuz::mostrarColor(uint32_t color) {
    if (!inicializada) return;
    strip.setPixelColor(0, color);
    strip.show();
}

void ControlLuz::configurarLuzFondo(bool encendido) {
    // Solo Pantalla manipula GPIO 38: no hay duplicacion ni polaridad opuesta.
    Pantalla::configurarLuzFondo(encendido);
}

void ControlLuz::cambiarColorPorNombre(const String& color) {
    mostrarColor(obtenerColorPorNombre(color));
}

uint32_t ControlLuz::obtenerColorPorNombre(const String& color) {
    if (color.equalsIgnoreCase("rojo")) return Adafruit_DotStar::Color(255,0,0);
    if (color.equalsIgnoreCase("verde")) return Adafruit_DotStar::Color(0,255,0);
    if (color.equalsIgnoreCase("azul")) return Adafruit_DotStar::Color(0,0,255);
    if (color.equalsIgnoreCase("amarillo")) return Adafruit_DotStar::Color(255,130,0);
    if (color.equalsIgnoreCase("morado")) return Adafruit_DotStar::Color(160,0,255);
    if (color.equalsIgnoreCase("blanco")) return Adafruit_DotStar::Color(255,255,255);
    return 0;
}
