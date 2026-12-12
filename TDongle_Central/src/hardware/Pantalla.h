#ifndef PANTALLA_H
#define PANTALLA_H
#include <Arduino.h>
#include "../terceros/Adafruit_GFX_Library/Adafruit_GFX.h"
#include "../terceros/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7735.h"
#include "../librerias/GeometriaPantalla.h"
class PanelTDongle final:public Adafruit_ST7735 {
public:
    using Adafruit_ST7735::Adafruit_ST7735;
    void ajustar(unsigned perfil,unsigned giro){const auto& p=GeometriaPantalla::perfiles[perfil];setColRowStart(p.columna,p.fila);setRotation(giro?1:3);
        uint8_t madctl=(giro?ST77XX_MADCTL_MY:ST77XX_MADCTL_MX)|ST77XX_MADCTL_MV|(p.bgr?ST7735_MADCTL_BGR:ST77XX_MADCTL_RGB);
        sendCommand(ST77XX_MADCTL,&madctl,1);sendCommand(p.invertir?ST77XX_INVON:ST77XX_INVOFF);}
};

class Pantalla {
public:
    static void inicializar();
    static void mostrarInfoAP(const String& ssid, const String& clave, const String& ip);
    static void actualizarCuentaAP(int segundos);
    static void mostrarIdentificador(const String& identificador);
    static void mostrarMensaje(const String& mensaje);
    static void mostrarEstadoCliente(const String& identificador, const String& ip);
    static void actualizarEstadoHTTP(const String& estado);
    static void limpiarPantalla();
    static void limpiarBanda(uint8_t fila);
    static void regionRGB(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint16_t* pixeles);
    static void bandaContenido(bool inferior,const char* texto,uint16_t color);
    static void tramoLinea(uint8_t fila,uint8_t columna,const char* texto,uint16_t color);
    static void tarjetaClave(const char* clave);
    static void linea(uint8_t fila,const char* texto,uint16_t color);
    static void configurarLuzFondo(bool encendido);
    static void pasoEnergia(uint32_t ahora,uint8_t brillo);
    static bool listaParaDibujar();
    static uint8_t brilloActual();
    static bool pwmDisponible();
    static void ajustarPerfil(unsigned perfil,unsigned giro);
    static bool guardarPerfil();
    static void restaurarPerfil();
    static unsigned perfilActual();
    static unsigned giroActual();
    static void mostrarPatron();
private:
    static PanelTDongle tft;
    static bool inicializada;
    static void centrarTexto(const String& texto, int y, uint16_t color = ST7735_WHITE);
    static void configurarEstiloTexto(uint8_t tamano, uint16_t color, uint16_t fondo);
    Pantalla() = delete;
};
#endif
