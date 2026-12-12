#include "Pantalla.h"
#include "Equipo.h"
#include "RetroiluminacionPWM.h"
#include <Preferences.h>
#include <SPI.h>
#include "../terceros/Adafruit_GFX_Library/glcdfont.c"
#include "../../ConfiguracionFirmware.h"

// Mismos pines y controlador. La transferencia rapida usa el periferico FSPI.
#if TD_TFT_SPI_HARDWARE
namespace { SPIClass busPantalla(FSPI); }
PanelTDongle Pantalla::tft(&busPantalla,Equipo::PIN_TFT_CS,Equipo::PIN_TFT_DC,Equipo::PIN_TFT_RST);
#else
PanelTDongle Pantalla::tft(Equipo::PIN_TFT_CS,Equipo::PIN_TFT_DC,Equipo::PIN_TFT_MOSI,Equipo::PIN_TFT_SCLK,Equipo::PIN_TFT_RST);
#endif
bool Pantalla::inicializada = false;

namespace {
unsigned perfil=0,giro=0,perfilGuardado=0,giroGuardado=0;
bool dormida=false,despertando=false;
uint32_t cambioReposo=0;
RetroiluminacionPWM retro;
// La fuente clasica de GFX ocupa 6x8 pixeles por caracter a escala 1.
// No interpreta UTF-8. Sustituimos caracteres no ASCII por '?' para no
// dibujar bytes UTF-8 como glifos independientes.
String textoASCII(const String& texto) {
    String salida;
    salida.reserve(texto.length());
    for (unsigned int i = 0; i < texto.length(); ++i) {
        unsigned char c = texto[i];
        if (c >= 32 && c <= 126) salida += (char)c;
        else if (c == '\n') salida += '\n';
        else if ((c & 0xC0) != 0x80) salida += '?';
    }
    return salida;
}
}

void Pantalla::inicializar() {
    if (inicializada) return;
    pinMode(Equipo::PIN_TFT_BL, OUTPUT);
    digitalWrite(Equipo::PIN_TFT_BL, Equipo::LUZ_APAGADA);
#if TD_TFT_SPI_HARDWARE
    busPantalla.begin(Equipo::PIN_TFT_SCLK,-1,Equipo::PIN_TFT_MOSI,Equipo::PIN_TFT_CS);
#endif
    tft.initR(INITR_MINI160x80);
#if TD_TFT_SPI_HARDWARE
    tft.setSPISpeed(16000000);
#endif
    Preferences p;if(p.begin("td-tft",true)){unsigned a=p.getUChar("perfil",0),b=p.getUChar("giro",0);if(GeometriaPantalla::valido(a,b)){perfil=a;giro=b;}p.end();}
    perfilGuardado=perfil;giroGuardado=giro;tft.ajustar(perfil,giro);
    tft.setFont(nullptr);
    tft.setTextWrap(false);
    configurarEstiloTexto(1, ST7735_WHITE, ST7735_BLACK);
    tft.fillScreen(ST7735_BLACK);
    retro.iniciar(millis());
    inicializada = true;
    configurarLuzFondo(true);
    // Las dimensiones son una comprobacion de configuracion, no de hardware.
    if (tft.width() != 160 || tft.height() != 80)
        Serial.println("[TFT] Dimensiones logicas inesperadas.");
}

void Pantalla::configurarLuzFondo(bool encendido) {
    if(inicializada)retro.aplicar(millis(),encendido?32:0);
}
bool Pantalla::listaParaDibujar(){return inicializada&&!dormida&&!despertando;}
uint8_t Pantalla::brilloActual(){return retro.nivel();}
bool Pantalla::pwmDisponible(){return retro.disponible();}
void Pantalla::pasoEnergia(uint32_t ahora,uint8_t brillo){
    if(!inicializada)return;
    if(brillo&&!retro.disponible())retro.preparar(ahora);
    if(!retro.disponible())brillo=0;
    if(!brillo){
        retro.aplicar(ahora,0);
        if(!dormida&&(!despertando||uint32_t(ahora-cambioReposo)>=120)){
            tft.enableDisplay(false);tft.enableSleep(true);dormida=true;despertando=false;cambioReposo=ahora;
        }
        return;
    }
    if(dormida){
        if(uint32_t(ahora-cambioReposo)<120)return;
        tft.enableSleep(false);dormida=false;despertando=true;cambioReposo=ahora;return;
    }
    if(despertando){if(uint32_t(ahora-cambioReposo)<120)return;tft.enableDisplay(true);despertando=false;}
    retro.aplicar(ahora,brillo);
}

void Pantalla::limpiarPantalla() {
    if (inicializada) tft.fillScreen(ST7735_BLACK);
}

void Pantalla::configurarEstiloTexto(uint8_t tamano, uint16_t color, uint16_t fondo) {
    tft.setTextSize(tamano);
    tft.setTextColor(color, fondo);
}

void Pantalla::centrarTexto(const String& texto, int y, uint16_t color) {
    if (!inicializada || y < 0 || y + 8 > tft.height()) return;
    configurarEstiloTexto(1, color, ST7735_BLACK);
    String linea = textoASCII(texto);
    linea.replace('\n', ' ');
    unsigned int maximo = tft.width() / 6;
    if (linea.length() > maximo && maximo > 3) linea = linea.substring(0, maximo - 3) + "...";
    int16_t x1 = 0, y1 = 0;
    uint16_t ancho = 0, alto = 0;
    // API de Adafruit_GFX: no existe textWidth() en Adafruit_ST7735.
    tft.getTextBounds(linea.c_str(), 0, 0, &x1, &y1, &ancho, &alto);
    int x = (int(tft.width()) - int(ancho)) / 2 - x1;
    tft.setCursor(x < 0 ? 0 : x, y);
    tft.print(linea);
}

void Pantalla::mostrarInfoAP(const String& ssid, const String& clave, const String& ip) {
    if (!inicializada) return;
    limpiarPantalla();
    centrarTexto("PUNTO DE ACCESO", 2, ST7735_CYAN);
    tft.drawFastHLine(0, 12, tft.width(), ST7735_BLUE);
    centrarTexto("Red WiFi:", 16);
    centrarTexto(ssid, 26, ST7735_YELLOW);
    centrarTexto(String("Clave: ") + clave, 38);
    centrarTexto(String("http://") + ip, 50, ST7735_CYAN);
}

void Pantalla::actualizarCuentaAP(int segundos) {
    if (!inicializada) return;
    tft.fillRect(0, 64, tft.width(), 16, ST7735_BLACK);
    if (segundos < 0) centrarTexto("MODO RECUPERACION", 68, ST7735_YELLOW);
    else centrarTexto(String("Configurar: ") + segundos + " s", 68, ST7735_GREEN);
}

void Pantalla::mostrarIdentificador(const String& identificador) {
    mostrarMensaje(String("ID: ") + identificador);
}

void Pantalla::mostrarMensaje(const String& mensaje) {
    if (!inicializada) return;
    limpiarPantalla();
    String texto = textoASCII(mensaje);
    String lineas[8];
    unsigned int ancho = tft.width() / 6;
    if (ancho == 0) return;
    unsigned int inicio = 0, cantidad = 0;
    while (inicio < texto.length() && cantidad < 8) {
        unsigned int fin = inicio;
        while (fin < texto.length() && fin - inicio < ancho && texto[fin] != '\n') ++fin;
        lineas[cantidad++] = texto.substring(inicio, fin);
        inicio = fin;
        if (inicio < texto.length() && texto[inicio] == '\n') ++inicio;
    }
    if (inicio < texto.length() && cantidad && ancho > 3) {
        lineas[cantidad-1] = lineas[cantidad-1].substring(0, ancho-3) + "...";
    }
    int y = (tft.height() - int(cantidad * 10)) / 2;
    if (y < 0) y = 0;
    for (unsigned int i = 0; i < cantidad; ++i) centrarTexto(lineas[i], y + i * 10);
}

void Pantalla::mostrarEstadoCliente(const String& identificador, const String& ip) {
    if (!inicializada) return;
    limpiarPantalla();
    centrarTexto("WIFI CONECTADO", 2, ST7735_GREEN);
    tft.drawFastHLine(0, 12, tft.width(), ST7735_BLUE);
    centrarTexto("Identificador:", 17);
    centrarTexto(identificador, 28, ST7735_YELLOW);
    centrarTexto(String("IP: ") + ip, 43);
}

void Pantalla::actualizarEstadoHTTP(const String& estado) {
    if (!inicializada) return;
    tft.fillRect(0, 60, tft.width(), 20, ST7735_BLACK);
    centrarTexto(estado, 65, ST7735_CYAN);
}

// Extensiones: no cambian constructor, pines, initR, rotacion ni orden de color.
void Pantalla::bandaContenido(bool inferior,const char* texto,uint16_t color){
    if(!inicializada||!texto)return;
    char salida[26];size_t n=0;
    for(;n<25&&texto[n];++n){const unsigned char c=texto[n];salida[n]=c>=32&&c<=126?char(c):'?';}
    salida[n]=0;tft.fillRect(0,inferior?70:0,160,10,ST7735_BLACK);
    tft.setTextSize(1);tft.setTextColor(color,ST7735_BLACK);tft.setCursor(4,inferior?71:1);tft.print(salida);
}
void Pantalla::regionRGB(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint16_t* pixeles) {
    if (!inicializada || !pixeles || !w || !h || x>=160 || y>=80 || w>160-x || h>80-y) return;
    tft.startWrite(); tft.setAddrWindow(x,y,w,h); tft.writePixels(pixeles,uint32_t(w)*h); tft.endWrite();
}
void Pantalla::linea(uint8_t fila,const char* texto,uint16_t color) {
    if (!inicializada || fila>=GeometriaPantalla::FILAS || !texto) return;
    char salida[27]; size_t i=0; for(;i<25 && texto[i];++i){unsigned char c=texto[i];salida[i]=c>=32&&c<=126?c:'?';}for(;i<25;++i)salida[i]=' ';salida[25]=0;
    tft.setTextSize(1);tft.setTextColor(color,ST7735_BLACK);tft.setCursor(GeometriaPantalla::X,GeometriaPantalla::Y+fila*10);tft.print(salida);
}

// Limpieza cooperativa: no altera la configuracion original del ST7735.
void Pantalla::limpiarBanda(uint8_t fila) {
    if (inicializada && fila<8) tft.fillRect(0,fila*10,160,10,ST7735_BLACK);
}

// Dibujo diferencial de caracteres. Mismo origen, fuente, fondo y orientacion.
void Pantalla::tramoLinea(uint8_t fila,uint8_t columna,const char* texto,uint16_t color) {
    if (!inicializada || fila>=GeometriaPantalla::FILAS || columna>=GeometriaPantalla::COLUMNAS || !texto) return;
    char salida[GeometriaPantalla::COLUMNAS+1];size_t n=0;const size_t limite=GeometriaPantalla::COLUMNAS-columna;
    for(;n<limite&&texto[n];++n){const unsigned char c=texto[n];salida[n]=c>=32&&c<=126?char(c):'?';}
    if(!n)return;
    salida[n]=0;
    // Fuente clasica GFX en un bloque RGB565: una transaccion, no una por pixel.
    static uint16_t pixeles[GeometriaPantalla::COLUMNAS*6*8];
    const unsigned ancho=unsigned(n)*6;
    for(unsigned y=0;y<8;++y)for(unsigned x=0;x<ancho;++x){
        const unsigned glifo=static_cast<unsigned char>(salida[x/6]),col=x%6;
        const bool tinta=col<5&&(pgm_read_byte(font+glifo*5+col)&(1u<<y));
        pixeles[y*ancho+x]=tinta?color:ST7735_BLACK;
    }
    regionRGB(GeometriaPantalla::X+columna*6,GeometriaPantalla::Y+fila*10,ancho,8,pixeles);
}

void Pantalla::tarjetaClave(const char* clave){
    if(!inicializada||!clave||strlen(clave)!=10)return;
    tft.fillRoundRect(4,24,152,29,4,ST7735_WHITE);
    tft.drawRoundRect(4,24,152,29,4,ST7735_CYAN);
    tft.setFont(nullptr);tft.setTextSize(2);tft.setTextColor(ST7735_BLACK,ST7735_WHITE);tft.setCursor(14,31);
    for(unsigned i=0;i<10;++i){if(i==5)tft.write('-');tft.write(clave[i]);}
    tft.setTextSize(1);tft.setTextColor(ST7735_WHITE,ST7735_BLACK);
}

void Pantalla::ajustarPerfil(unsigned p,unsigned g){if(!inicializada||!GeometriaPantalla::valido(p,g))return;perfil=p;giro=g;tft.ajustar(p,g);}
bool Pantalla::guardarPerfil(){Preferences p;if(!p.begin("td-tft",false))return false;bool ok=p.putUChar("perfil",perfil)==1&&p.putUChar("giro",giro)==1&&p.getUChar("perfil",255)==perfil&&p.getUChar("giro",255)==giro;p.end();if(ok){perfilGuardado=perfil;giroGuardado=giro;}return ok;}
void Pantalla::restaurarPerfil(){ajustarPerfil(perfilGuardado,giroGuardado);}
unsigned Pantalla::perfilActual(){return perfil;}
unsigned Pantalla::giroActual(){return giro;}
void Pantalla::mostrarPatron(){
    if(!listaParaDibujar())return;tft.fillScreen(ST7735_BLACK);tft.drawRect(0,0,160,80,ST7735_WHITE);
    tft.drawRect(3,3,154,74,ST7735_YELLOW);tft.setTextSize(1);tft.setTextColor(ST7735_WHITE,ST7735_BLACK);
    tft.setCursor(8,9);tft.print("160 x 80 - CUATRO BORDES");tft.setCursor(8,23);tft.print("ARRIBA / IZQUIERDA");
    tft.fillRect(8,38,40,12,ST7735_RED);tft.fillRect(58,38,40,12,ST7735_GREEN);tft.fillRect(108,38,40,12,ST7735_BLUE);
    tft.setCursor(8,55);tft.print("ROJO    VERDE    AZUL");tft.setCursor(8,66);tft.print("Guardar si se ve bien");
}
