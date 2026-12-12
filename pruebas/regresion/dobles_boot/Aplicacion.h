#pragma once
#include <cstring>
#include <stdint.h>
#include "librerias/MenuLocal.h"
#include "librerias/Temporizador.h"
#include "librerias/Regulador.h"
// Frontera simulada para compilar Aplicacion.cpp real, incluidos el interprete
// de gestos, menu, temporizadores y politica de potencia de produccion.
inline uint32_t relojDoble=0;inline bool botonDoble=false;
inline uint32_t millis(){return relojDoble;}inline int digitalRead(int){return botonDoble?0:1;}
constexpr int LOW=0,INPUT_PULLUP=2;inline void pinMode(int,int){}inline void delay(int){}
namespace ControlLuz{inline void inicializar(){}}
namespace Pantalla{inline void inicializar(){}inline void pasoEnergia(uint32_t,unsigned){}inline int perfilActual(){return 0;}inline int giroActual(){return 0;}inline void ajustarPerfil(int,int){}inline bool guardarPerfil(){return true;}inline void restaurarPerfil(){}inline bool pwmDisponible(){return true;}inline bool listaParaDibujar(){return true;}inline unsigned brilloActual(){return 32;}}
inline struct WifiDoble{unsigned localIP(){return 1;}unsigned softAPIP(){return 2;}} WiFi;
struct RedDoble{bool cambio=false;bool recuperacion(){return false;}void iniciar(uint32_t){}bool recuperarAcceso(){return true;}bool usarRepetidor(uint32_t){return true;}bool probando(){return false;}bool perfil(){return true;}bool origenDisponible(){return true;}bool punto(){return true;}bool conectado(){return true;}bool encaminando(){return true;}bool cambioEnMs(uint32_t){return cambio;}};
struct MonitorDoble{uint32_t g=0;void cerrar(const char* =nullptr){}uint32_t conexion(){return g;}MonitorDoble& sesion(){return *this;}bool vigente(uint32_t){return g!=0;}};
struct VinculoDoble{bool a=false,r=true;unsigned cierres=0,aperturas=0;bool propietario(unsigned,uint32_t){return false;}bool activa(){return a;}bool reservada(){return r;}void paso(uint32_t,bool,bool){}void cerrar(){++cierres;a=r=false;}void abrir(uint32_t){++aperturas;}};
struct TecladoDoble{bool espera=false,escribe=false;unsigned confirmaciones=0;void cancelar(){espera=escribe=false;}bool pendiente(){return espera;}bool ocupado(){return espera||escribe;}bool escribiendo(){return escribe;}bool consumirInicio(){return false;}void confirmar(uint32_t){++confirmaciones;espera=false;}void paso(uint32_t,bool,bool,bool){}};
struct RemotaDoble{bool v=false,act=false;unsigned cancelaciones=0;bool visible(){return v;}bool activa(){return act||v;}bool salvapantallas(){return v;}void cancelar(){++cancelaciones;v=act=false;}void paso(uint32_t,bool,bool,bool,bool){}};
struct PerfilDoble{void cargar(){}unsigned modo(){return 0;}unsigned nivel(){return 1;}bool guardar(unsigned,unsigned){return true;}};
struct CacheDoble{void invalidar(){}};
struct InternetDoble{void observar(bool){}};
struct AnuncioDoble{void paso(uint32_t,bool,bool,bool,bool,uint32_t,uint32_t){}};
class Aplicacion{
public:
    char avisoMenu[26]{},claveDibujada[11]{};
    MenuLocal menu;VinculoDoble vinculo;MonitorDoble monitor,monitorLan,*monitorActual=nullptr;
    TecladoDoble teclado;RemotaDoble pantallaRemota;PerfilDoble perfilLuz;RedDoble red;InternetDoble internet;AnuncioDoble anuncio;
    CacheDoble lineas,tramos;GestosBoton gestos;Regulador regulador;Regulador::Salida objetivo{80,80,32,0,false,false,false};
    Temporizador<1000> relojEnergia;static constexpr uint32_t PERIODO_PANTALLA=100;Temporizador<PERIODO_PANTALLA> relojPantalla;
    bool parada=false,pantallaManual=true,usbOk=true,hidPermitido=true,tftPermitida=true,tempValida=true,contenidoDibujado=false;
    unsigned maxBrillo=64,vistaMenuAnterior=999;
    void cerrarVinculo();void perderCanal();void iniciar();void rearmarBusqueda(uint32_t);void atenderMenu(GestosBoton::Evento,uint32_t);void paso();
    void aplicarCPU(unsigned,uint32_t){}void iniciarTransporte(){}void actualizarRed(uint32_t){}void atenderTransporte(uint32_t){}void actualizarPantalla(uint32_t){}void actualizarLuz(uint32_t){}
    void actualizarEnergia(uint32_t t){objetivo=regulador.paso(t,{true,400,false,true,true,-40,-127},80,maxBrillo);}
};
