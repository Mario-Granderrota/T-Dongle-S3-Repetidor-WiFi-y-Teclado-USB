#include "Aplicacion.h"
#include <cassert>
#include <cstdio>
using M=PotenciaAdaptativa::Modo;
int main(){
    Aplicacion a;
    a.actualizarEnergia(0);assert(txHardware==72&&a.regulador.modoPotencia()==M::Busqueda);
    a.actualizarEnergia(180000);assert(txHardware==44&&a.regulador.modoPotencia()==M::Reposo);
    a.monitor.g=5;a.vinculo={1,5,false}; // TCP sin actividad autenticada
    a.actualizarEnergia(300000);assert(txHardware==44);
    a.regulador.rearmarPotencia(301000);a.actualizarEnergia(301000);assert(txHardware==72);
    a.vinculo.reciente=true;a.actualizarEnergia(302000);a.actualizarEnergia(312000);
    a.monitor.g=0;a.actualizarEnergia(313000);assert(txHardware==72);
    a.actualizarEnergia(402999);assert(txHardware==72);
    fallaEscritura=true;a.actualizarEnergia(403000);assert(a.potenciaPedida==44&&a.errorPotencia!=ESP_OK&&txHardware==72);
    fallaEscritura=false;a.actualizarEnergia(404000);assert(txHardware==44&&a.errorPotencia==ESP_OK);
    a.maxPotencia4=28;a.actualizarEnergia(405000);assert(txHardware==28);
    a.regulador.rearmarPotencia(406000);a.actualizarEnergia(406000);assert(txHardware==28);
    a.maxPotencia4=80;MuestreoHardware::t=650;a.actualizarEnergia(407000);assert(txHardware==34);
    MuestreoHardware::t=700;auto n=escrituras;a.actualizarEnergia(408000);assert(a.parada&&WiFi.getMode()==WIFI_OFF&&escrituras==n);
    a.regulador.rearmarPotencia(409000);a.actualizarEnergia(409000);assert(a.parada&&WiFi.getMode()==WIFI_OFF&&escrituras==n);
    std::puts("OK: Energia.cpp real; techo SDK, reposo, rearme, corte, reintento de escritura, techo usuario, parada termica.");
}
