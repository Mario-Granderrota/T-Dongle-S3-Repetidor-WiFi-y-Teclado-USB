#include <cassert>
#include <cstdio>
#include <cstdint>
#include "librerias/Regulador.h"
using P=PotenciaAdaptativa;
static int valor(P& p,uint32_t t,P::Entrada e,int techo=80){return p.paso(t,e,techo).potencia4;}
int main(){
    P p; P::Entrada e{0,0,false,true,true,true,-40,-39};
    assert(valor(p,0,e)==80&&valor(p,60000,e)==80); // WPA sin propietario
    e.ruta=1;e.generacion=7;e.reciente=true;
    assert(valor(p,61000,e)==80&&valor(p,80999,e)==80&&valor(p,81000,e)==72);
    assert(valor(p,101000,e)==66&&valor(p,121000,e)==56&&valor(p,141000,e)==44);
    assert(valor(p,161000,e)==34&&valor(p,181000,e)==28&&valor(p,201000,e)==28);
    // La subida es inmediata; no bajar al recibir RSSI apenas mejor.
    e.rssiCliente=-61;assert(valor(p,202000,e)==56);
    e.rssiCliente=-59;assert(valor(p,222000,e)==56);
    e.rssiCliente=-39;assert(valor(p,242000,e)==44);
    // Router debil aunque el cliente este cerca.
    e.rssiOrigen=-80;assert(valor(p,243000,e)==80);
    e.rssiOrigen=-73;assert(valor(p,263000,e)==72);
    assert(valor(p,283000,e)==72);
    // Perdida TCP, subida inmediata y espera de dos minutos tras recuperacion.
    e.ruta=0;e.generacion=0;e.reciente=false;assert(valor(p,284000,e)==80);
    e.ruta=1;e.generacion=8;e.reciente=true;e.rssiOrigen=-40;
    assert(valor(p,285000,e)==80&&valor(p,404999,e)==80&&valor(p,405000,e)==72);
    e.reciente=false;assert(valor(p,406000,e)==80); // TCP en pie pero sin autenticacion reciente
    e.reciente=true;e.lista=false;assert(valor(p,407000,e)==80);
    e.lista=true;e.cliente=false;assert(valor(p,408000,e)==80); // AP desaparecido
    // LAN sin cliente AP: el router es el enlace fisico relevante.
    P lan;e={2,12,true,true,true,false,-42,-127};assert(valor(lan,0,e)==80);
    assert(valor(lan,20000,e)==72);e.rssiOrigen=-75;assert(valor(lan,21000,e)==72);
    e.rssiOrigen=-85;assert(valor(lan,22000,e)==80);
    e.origen=false;assert(valor(lan,23000,e)==80);
    e={2,12,true,true,true,true,-40,-82};assert(valor(lan,24000,e)==80); // cliente NAT adicional
    assert(valor(lan,25000,e,44)==44); // techo manual incluso en recuperacion
    // AP sin perfil; no confundir router no disponible con un AP de configuracion.
    P ap;e={1,1,true,false,true,true,-127,-40,false};assert(valor(ap,0,e)==80);
    assert(valor(ap,30000,e)==80);e.soloAP=true;assert(valor(ap,50000,e)==80&&valor(ap,70000,e)==72);
    e.rssiCliente=-127;assert(valor(ap,71000,e)==80);
    // Generacion/ruta nueva: nunca heredar reduccion de la anterior.
    P cambio;e={1,3,true,true,true,true,-35,-35};assert(valor(cambio,0,e)==80);
    assert(valor(cambio,20000,e)==72);e.generacion=4;assert(valor(cambio,21000,e)==80);
    e.ruta=2;assert(valor(cambio,22000,e)==80);
    // Desbordamiento de millis.
    P wrap;uint32_t t=UINT32_MAX-9000;e={1,1,true,true,true,true,-35,-35};
    assert(valor(wrap,t,e)==80&&valor(wrap,t+19999,e)==80&&valor(wrap,t+20000,e)==72);
    // Prioridad termica y limites de usuario.
    Regulador reg;Regulador::Entrada m{true,400,true,true,true,-35,-35,1,1,true};
    assert(reg.paso(0,m).potencia4==80);assert(reg.paso(20000,m).potencia4==72);
    m.temperatura10=630;m.reciente=false;auto s=reg.paso(21000,m);assert(s.etapa==4&&s.potencia4==72);
    m.temperatura10=650;s=reg.paso(22000,m);assert(s.etapa==5&&s.potencia4==34);
    m.temperatura10=700;s=reg.paso(23000,m);assert(s.parada&&s.brillo==0&&s.cpu==80);
    m.temperatura10=400;assert(reg.paso(24000,m).parada);
    Regulador sensor;m.valida=false;assert(sensor.paso(0,m).potencia4==56);
    assert(sensor.paso(1000,m,28).potencia4==28&&sensor.paso(30000,m).parada);
    std::puts("OK: sin vinculo, descenso 6 escalones, margen 4 dB, subida, router debil, reserva 120 s, silencio, AP/LAN, limite manual, AP sin perfil, cambio generacion, desbordamiento, sensor y enclavamiento termico.");
}
