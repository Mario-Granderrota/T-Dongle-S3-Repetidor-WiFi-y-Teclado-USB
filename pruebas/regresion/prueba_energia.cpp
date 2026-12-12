#include "Aplicacion.h"
#include <cassert>
#include <cstdio>
int main(){
    Aplicacion a;
    fallaLectura=true;a.actualizarEnergia(0);assert(escrituras==0&&!a.potenciaValida&&a.potenciaPedida==-1);
    fallaLectura=false;a.actualizarEnergia(1000);assert(a.potenciaValida&&a.limiteInicial==72&&txHardware==72);
    a.monitor.g=5;a.vinculo={1,5,true};
    a.actualizarEnergia(2000);a.actualizarEnergia(22000);assert(txHardware==72); // techo inicial SDK
    fallaEscritura=true;a.actualizarEnergia(42000);assert(a.potenciaPedida==66&&a.errorPotencia!=ESP_OK&&txHardware==72);
    fallaEscritura=false;a.actualizarEnergia(43000);assert(a.errorPotencia==ESP_OK&&txHardware==66);
    a.actualizarEnergia(62000);assert(txHardware==56);
    a.monitor.g=0;a.actualizarEnergia(63000);assert(txHardware==72); // recupera hasta el limite inicial
    a.cliente=false;a.monitorLan.g=4;a.vinculo={2,4,true};
    a.actualizarEnergia(64000);a.actualizarEnergia(184000);assert(txHardware==72);
    a.actualizarEnergia(204000);assert(txHardware==66);
    a.vinculo.reciente=false;a.actualizarEnergia(205000);assert(txHardware==72);
    a.maxPotencia4=44;a.actualizarEnergia(206000);assert(txHardware==44);
    MuestreoHardware::t=650;a.actualizarEnergia(207000);assert(txHardware==34);
    MuestreoHardware::t=700;auto n=escrituras;a.actualizarEnergia(208000);assert(a.parada&&WiFi.getMode()==WIFI_OFF&&escrituras==n);
    std::puts("OK: Energia.cpp real con doble de plataforma, lectura inicial, techo SDK, reintento de error, AP/LAN, silencio, limites y parada sin escribir radio apagada.");
}
