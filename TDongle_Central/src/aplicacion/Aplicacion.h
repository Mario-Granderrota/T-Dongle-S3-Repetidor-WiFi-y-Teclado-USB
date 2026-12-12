// Dependencias de la aplicacion WiFi.
#pragma once
#include <Arduino.h>
#include <esp_arduino_version.h>
#if !defined(CONFIG_IDF_TARGET_ESP32S3) || ESP_ARDUINO_VERSION_MAJOR != 4
#error Seleccionar ESP32S3 Dev Module y Arduino ESP32 4.0.0
#endif
#if ARDUINO_USB_MODE != 0 || ARDUINO_USB_CDC_ON_BOOT || ARDUINO_USB_MSC_ON_BOOT || ARDUINO_USB_DFU_ON_BOOT
#error USB-OTG (TinyUSB), CDC On Boot Disabled
#endif
#include "../librerias/MenuLocal.h"
#include "CodecCanal.h"
#include "../hardware/DescubridorUDP.h"
#include "../hardware/AnuncioWifi.h"
#include "MonitorWifi.h"
#include "TecladoLocal.h"
#include "PantallaRemota.h"
#include "../librerias/GestosBoton.h"
#include <esp32-hal-cpu.h>
#include "RedCentral.h"
#include "PruebaInternet.h"
#include "../hardware/MuestreoHardware.h"
#include "../hardware/Pantalla.h"
#include "../hardware/ControlLuz.h"
#include "../librerias/Regulador.h"
#include "../librerias/Contrato.h"
#include "../librerias/LineasPendientes.h"
#include "../librerias/TramosTexto.h"
#include "../librerias/Temporizador.h"
#include "../librerias/Iluminacion.h"
#include "../librerias/RotuloRed.h"
#include "PerfilLuz.h"


#include "../librerias/ContratoGenerado.h"
// Una instancia propietaria; los modulos no exportan estado mutable.
class Aplicacion final {
    char avisoMenu[26]{},claveDibujada[11]{};
    MenuLocal menu;VinculoWifi vinculo;CodecCanal codec;DescubridorUDP descubridor;
    bool hidPermitido=true,tftPermitida=true,cifrarRespuesta=false;
    unsigned origenActual=0;
    char respuestaCanal[ContratoComun::MAX_RESPUESTA+1]{};
    void atenderMenu(GestosBoton::Evento e,uint32_t ahora);
    void ejecutarOrden(Contrato::Orden& o,uint32_t ahora);
    void cerrarVinculo();
    void perderCanal();
    AnuncioWifi anuncio;
    MonitorWifi monitor, monitorLan;
    MonitorWifi* monitorActual=nullptr;
    PantallaRemota pantallaRemota;
    bool contenidoDibujado=false;
    unsigned vistaMenuAnterior=999, escenaDibujada=999;
    TecladoLocal teclado;
    Iluminacion iluminacion;PerfilLuz perfilLuz;
    void actualizarLuz(uint32_t ahora);
    bool usbOk=false;
    RedCentral red;
    PruebaInternet internet;
    Regulador regulador;
    Regulador::Salida objetivo{80,80,32,0,false,false,false};
    LineasPendientes lineas;
    TramosTexto tramos;
    Temporizador<100> relojRed;
    Temporizador<1000> relojClientes;
    Temporizador<1000> relojEnergia;
    Temporizador<5> relojMonitor;
    static constexpr uint32_t PERIODO_PANTALLA=100;
    Temporizador<PERIODO_PANTALLA> relojPantalla;
    int temperatura10=0, rssiCliente=-127;
    bool tempValida=false, listaValida=false, cliente=false, parada=false, cpuOk=false;
    GestosBoton gestos;
    uint8_t pagina=0;
    void seleccionarPagina(uint8_t nueva,uint32_t ahora);
    bool panelAnterior=false, pantallaManual=true;
    unsigned maxBrillo=64, maxPotencia4=80;
    int8_t potenciaReal=0;
    bool potenciaValida=false;
    int limiteInicial=80, potenciaPedida=-1;
    esp_err_t errorPotencia=ESP_ERR_INVALID_STATE;
    uint32_t tPotencia=0,tCpu=0, cambiosCPU=0;
    unsigned cpuPedida=80;
    bool primerCpu=true;

    void iniciarTransporte();
    void atenderTransporte(uint32_t ahora);
    void responder(uint32_t id,bool ok,const char* texto,bool wifi=false);
    void procesarOrden(Contrato::Orden& o,uint32_t ahora,bool wifi=false);
    void publicarEstado(uint32_t id,uint32_t ahora,bool wifi=false);
    void actualizarEnergia(uint32_t ahora);
    void rearmarBusqueda(uint32_t ahora);
    void aplicarCPU(unsigned frecuencia,uint32_t ahora);
    void aplicarPotencia(uint32_t ahora);
    void detenerRadio();
    void actualizarPantalla(uint32_t ahora);
    void actualizarRed(uint32_t ahora);
public:
    Aplicacion()=default;
    void iniciar();
    void paso();
    Aplicacion(const Aplicacion&)=delete;
    Aplicacion& operator=(const Aplicacion&)=delete;
};
