#include "hardware/RetroiluminacionPWM.h"
#include <cassert>
#include <cstdio>
int main(){
 RetroiluminacionPWM r; r.iniciar(0); assert(r.disponible()&&r.nivel()==0&&cicloReal==256);
 for(unsigned i=1;i<=255;++i){auto antes=cicloReal;r.aplicar(i,i);assert(cicloReal<antes&&r.nivel()==i);}
 assert(cicloReal==0);auto w=writes;r.aplicar(300,255);assert(writes==w);
 r.aplicar(301,0);assert(cicloReal==256&&r.nivel()==0);
 falloWrite=true;r.aplicar(302,64);assert(!r.disponible()&&r.nivel()==0&&gpio==HIGH&&!conectado);
 auto a=attaches;r.preparar(1301);assert(attaches==a);falloWrite=false;falloAttach=true;r.preparar(1302);assert(attaches==a+1&&!r.disponible()&&gpio==HIGH);
 falloAttach=false;r.preparar(2301);assert(attaches==a+1);r.preparar(2302);assert(r.disponible()&&cicloReal==256&&r.nivel()==0);r.aplicar(2303,64);assert(r.nivel()==64&&cicloReal==192);
 RetroiluminacionPWM desborde;falloAttach=true;desborde.iniciar(0xffffff00u);assert(!desborde.disponible());falloAttach=false;desborde.preparar(0xffffff00u+999u);assert(!desborde.disponible());desborde.preparar(0xffffff00u+1000u);assert(desborde.disponible()&&cicloReal==256);
 std::puts("OK PWM: 256 niveles inversos, extremos, cache, fallo seguro, reintento acotado y desbordamiento.");
}
