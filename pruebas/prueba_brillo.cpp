#include "librerias/Regulador.h"
#include <cassert>
#include <cstdio>
#include <algorithm>
static Regulador::Entrada entrada(int t,bool ap=true,bool lan=false,bool valida=true){return {valida,t,ap,true,true,-43,ap?-40:-127,ap?1u:lan?2u:0u,ap||lan?1u:0u,ap||lan,false};}
int main(){
 const int temp[]={400,520,560,600,630,650};
 const unsigned techo[]={255,128,102,24,12,0};
 const unsigned niveles[]={13,26,38,51,64,102,153,204,255};
 for(unsigned i=0;i<6;++i){
  for(unsigned j=0;j<=255;++j){
   Regulador ap,lan,local,reposo,invalido;
   local.registrarUsoPantalla(0);
   const auto a=ap.paso(0,entrada(temp[i]),80,j), l=lan.paso(0,entrada(temp[i],false,true),80,j), b=local.paso(0,entrada(temp[i],false,false),80,j), r=reposo.paso(0,entrada(temp[i],false,false),80,j);
   assert(a.etapa==i&&a.brillo==std::min(j,techo[i]));assert(l.brillo==a.brillo&&b.brillo==a.brillo);assert(r.brillo==std::min(32u,a.brillo));
   // Temperatura conocida primero; despues falla el sensor sin liberar techo.
   invalido.paso(0,entrada(temp[i]),80,j);assert(invalido.paso(1,entrada(temp[i],true,false,false),80,j).brillo==std::min(32u,a.brillo));
   // Interaccion local no modifica la politica de CPU/TX.
   assert(b.cpu==r.cpu&&b.potencia4==r.potencia4&&b.limitadoEnlace==r.limitadoEnlace);
  }
  std::printf("OK etapa %u: 256 consignas, AP/LAN/local/reposo/sensor, techo %u/255\n",i,techo[i]);
 }
 for(auto n:niveles)assert(Regulador::porcentajeBrillo(n)==(n*100+127)/255);
 Regulador local;local.registrarUsoPantalla(0xffff0000u);assert(local.paso(0xffff0000u,entrada(400,false,false),80,255).brillo==255);
 assert(local.paso(0xffff0000u+119999u,entrada(400,false,false),80,255).brillo==255);
 assert(local.paso(0xffff0000u+120000u,entrada(400,false,false),80,255).brillo==32);
 local.registrarUsoPantalla(0xffff0000u+120001u);assert(local.paso(0xffff0000u+120001u,entrada(400,false,false),80,255).brillo==255);
 Regulador invalido;assert(invalido.paso(0,entrada(400,true,false,false),80,255).brillo<=32);assert(invalido.paso(30000,entrada(400,true,false,false),80,255).parada);
 Regulador calor;calor.registrarUsoPantalla(0);auto x=calor.paso(0,entrada(700),80,255);assert(x.parada&&x.brillo==0);x=calor.paso(120000,entrada(400),80,255);assert(x.parada&&x.brillo==0);
 Regulador histeresis;assert(histeresis.paso(0,entrada(600),80,255).brillo==24);assert(histeresis.paso(1000,entrada(550),80,255).brillo==24);assert(histeresis.paso(61000,entrada(550),80,255).brillo==102);
 std::puts("OK: 1536 consignas x cinco escenarios, reposo a 120s, desbordamiento, sensor invalido, parada e histeresis. CPU/TX sin cambio por uso local.");
}
