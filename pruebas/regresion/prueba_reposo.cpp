#include <cassert>
#include <cstdio>
#include "librerias/Regulador.h"
#include "librerias/GestosBoton.h"
using P=PotenciaAdaptativa;using M=P::Modo;
static void exige(P& p,uint32_t t,P::Entrada e,int esperado,M modo,int techo=80){auto s=p.paso(t,e,techo);assert(s.potencia4==esperado&&p.modo()==modo);if(modo==M::Reposo)assert(!s.protegeEnlace);}
int main(){
    P::Entrada sin{0,0,false,true,true,true,-35,-35}, con{1,1,true,true,true,true,-35,-35};
    P p;exige(p,0,sin,80,M::Busqueda);exige(p,179999,sin,80,M::Busqueda);exige(p,180000,sin,44,M::Reposo);
    // Ni asociacion, ni identificador de TCP, ni RSSI malo rearman.
    sin.ruta=1;sin.generacion=7;sin.rssiOrigen=-90;sin.rssiCliente=-90;
    exige(p,360000,sin,44,M::Reposo);exige(p,86400000,sin,44,M::Reposo);
    exige(p,86401000,sin,28,M::Reposo,28);
    // Evento real del interprete de BOOT, no pulsacion cruda.
    GestosBoton boton;using G=GestosBoton::Evento;
    assert(boton.paso(86402000,true)==G::Nada);assert(boton.paso(86402030,true)==G::Nada);
    assert(boton.paso(86402100,false)==G::Nada);assert(boton.paso(86402130,false)==G::Nada);
    auto evento=boton.paso(86402400,false);assert(evento==G::Simple);p.rearmar(86402400);
    exige(p,86402400,sin,80,M::Busqueda);exige(p,86582399,sin,80,M::Busqueda);exige(p,86582400,sin,44,M::Reposo);
    // Recuperacion autentica a baja potencia; no necesita pulsacion.
    exige(p,86583000,con,44,M::Regulacion);exige(p,86593000,con,44,M::Regulacion);
    exige(p,86603000,con,34,M::Regulacion);exige(p,86623000,con,28,M::Regulacion);
    exige(p,86624000,sin,80,M::Busqueda);exige(p,86713999,sin,80,M::Busqueda);
    exige(p,86714000,sin,44,M::Reposo);
    // Un enlace fugaz no concede un nuevo periodo de alta potencia.
    exige(p,86715000,con,44,M::Regulacion);exige(p,86716000,sin,44,M::Reposo);
    P f;exige(f,0,con,80,M::Regulacion);exige(f,10000,con,80,M::Regulacion);
    exige(f,20000,sin,80,M::Busqueda);exige(f,70000,con,80,M::Regulacion);
    exige(f,71000,sin,80,M::Busqueda);exige(f,109999,sin,80,M::Busqueda);exige(f,110000,sin,44,M::Reposo);
    // El vencimiento original sigue contando durante una autenticacion breve.
    P b;exige(b,0,sin,80,M::Busqueda);exige(b,179000,con,80,M::Regulacion);exige(b,180100,sin,44,M::Reposo);
    // En LAN el peor enlace sigue limitando y se permite recuperar solo con autenticacion.
    con.ruta=2;con.rssiOrigen=-82;exige(b,181000,con,80,M::Regulacion);exige(b,182000,sin,44,M::Reposo);
    // Desbordamiento de millis, incluso durante el plazo manual.
    P w;uint32_t t=UINT32_MAX-40000u;w.rearmar(t);exige(w,t+179999u,sin,80,M::Busqueda);exige(w,t+180000u,sin,44,M::Reposo);
    exige(w,t+181000u,con,80,M::Regulacion);exige(w,t+191000u,con,80,M::Regulacion);exige(w,t+192000u,sin,80,M::Busqueda);exige(w,t+282000u,sin,44,M::Reposo);
    // Reposo enclavado incluso en otro ciclo de millis.
    exige(w,t+1000u,sin,44,M::Reposo);
    // El rearme no supera los techos termicos ni rompe el enclavamiento.
    Regulador reg;Regulador::Entrada m{true,650,false,true,false,-127,-127};
    assert(reg.paso(0,m).potencia4==34);assert(reg.paso(180000,m).potencia4==34&&reg.modoPotencia()==M::Reposo);
    reg.rearmarPotencia(180001);assert(reg.paso(180001,m).potencia4==34&&reg.modoPotencia()==M::Busqueda);
    m.temperatura10=700;assert(reg.paso(180002,m).parada);reg.rearmarPotencia(180003);assert(reg.paso(180003,m).parada);
    std::puts("OK: busqueda inicial/manual 180 s, corte 90 s, reposo 11 dBm, techo manual, gesto BOOT, retorno autenticado, antiflapeo, LAN, wrap y temperatura.");
}
