#pragma once
#include <stdint.h>
#include "librerias/Regulador.h"
// Doble de frontera hardware para compilar Energia.cpp sin Arduino.
using esp_err_t=int;
constexpr int ESP_OK=0,ESP_ERR_INVALID_STATE=-1,WIFI_OFF=0;
inline bool fallaLectura=false,fallaEscritura=false;
inline int8_t txHardware=72;
inline unsigned escrituras=0,frecuenciaCPU=80;
inline esp_err_t esp_wifi_get_max_tx_power(int8_t* v){if(fallaLectura)return -1;*v=txHardware;return ESP_OK;}
inline esp_err_t esp_wifi_set_max_tx_power(int8_t v){++escrituras;if(fallaEscritura)return -1;txHardware=v;return ESP_OK;}
inline unsigned getCpuFrequencyMhz(){return frecuenciaCPU;}
inline bool setCpuFrequencyMhz(unsigned v){frecuenciaCPU=v;return true;}
inline uint32_t millis(){return 0;}
inline struct WifiDoble{int modo=3;int getMode()const{return modo;}void mode(int v){modo=v;}void disconnect(bool,bool){}void setAutoReconnect(bool){}} WiFi;
namespace MuestreoHardware{inline bool valida=true;inline int t=400;inline bool temperatura(int& v){v=t;return valida;}}
namespace Pantalla{inline void pasoEnergia(uint32_t,unsigned){}}
struct RedDoble{bool origen=true,perfil_=true,prueba=false;int senal=-40;bool conectado()const{return origen;}int rssi()const{return senal;}bool perfil()const{return perfil_;}bool probando()const{return prueba;}void autorizarNat(bool){}void apOn(bool){}};
struct MonitorDoble{uint32_t g=0;bool vigente_=true;uint32_t conexion()const{return g;}MonitorDoble& sesion(){return *this;}bool vigente(uint32_t)const{return vigente_;}};
struct VinculoDoble{unsigned ruta=0;uint32_t g=0;bool reciente=false;bool propietario(unsigned r,uint32_t n)const{return ruta==r&&g==n;}bool actividadReciente(uint32_t)const{return reciente;}};
class Aplicacion{
public:
    Regulador regulador;Regulador::Salida objetivo{80,80,32,0,false,false,false};
    RedDoble red;MonitorDoble monitor,monitorLan;VinculoDoble vinculo;
    int temperatura10=0,rssiCliente=-40;bool tempValida=false,listaValida=true,cliente=true,parada=false,cpuOk=false;
    unsigned maxBrillo=64,maxPotencia4=80;int8_t potenciaReal=0;bool potenciaValida=false;
    int limiteInicial=80,potenciaPedida=-1;esp_err_t errorPotencia=ESP_ERR_INVALID_STATE;
    uint32_t tPotencia=0,tCpu=0,cambiosCPU=0;unsigned cpuPedida=80;bool primerCpu=true;
    void aplicarCPU(unsigned,uint32_t);void aplicarPotencia(uint32_t);void detenerRadio();void actualizarEnergia(uint32_t);
};
