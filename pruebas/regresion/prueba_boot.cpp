#include "Aplicacion.h"
#include <cassert>
#include <cstdio>
using M=PotenciaAdaptativa::Modo;
static void paso(Aplicacion& a,uint32_t t,bool b=false){relojDoble=t;botonDoble=b;a.paso();}
static void clic(Aplicacion& a,uint32_t t){paso(a,t,true);paso(a,t+30,true);paso(a,t+100,false);paso(a,t+130,false);paso(a,t+401,false);paso(a,t+402,false);}
static void doble(Aplicacion& a,uint32_t t){paso(a,t,true);paso(a,t+30,true);paso(a,t+100,false);paso(a,t+130,false);paso(a,t+180,true);paso(a,t+210,true);paso(a,t+250,false);paso(a,t+280,false);paso(a,t+281,false);}
static void reposo(Aplicacion& a){paso(a,0);paso(a,180000);assert(a.regulador.modoPotencia()==M::Reposo);}
int main(){
    Aplicacion a;reposo(a);a.pantallaManual=false;a.maxBrillo=0;clic(a,181000);
    assert(a.regulador.modoPotencia()==M::Busqueda&&a.objetivo.potencia4==80&&a.vinculo.r&&a.vinculo.cierres==0&&!a.menu.abierto()&&a.pantallaManual);
    paso(a,361402);assert(a.regulador.modoPotencia()==M::Reposo);doble(a,362000);
    assert(a.regulador.modoPotencia()==M::Busqueda&&a.vinculo.aperturas==1&&a.vinculo.cierres==1&&a.menu.vista()==MenuLocal::Vista::Vincular);
    Aplicacion b;reposo(b);b.pantallaRemota.v=true;clic(b,181000);
    assert(!b.pantallaRemota.v&&b.pantallaRemota.cancelaciones==1&&b.regulador.modoPotencia()==M::Busqueda&&!b.menu.abierto()&&b.vinculo.cierres==0);
    Aplicacion c;reposo(c);c.teclado.espera=true;clic(c,181000);
    assert(c.teclado.confirmaciones==1&&c.regulador.modoPotencia()==M::Reposo&&c.vinculo.cierres==0);
    Aplicacion d;reposo(d);d.menu.mostrar(MenuLocal::Vista::Menu);clic(d,181000);
    assert(d.menu.seleccion()==1&&d.regulador.modoPotencia()==M::Busqueda&&d.vinculo.cierres==0);
    Aplicacion e;reposo(e);e.parada=true;clic(e,181000);assert(e.regulador.modoPotencia()==M::Reposo);
    Aplicacion f;reposo(f);f.menu.mostrar(MenuLocal::Vista::Energia);f.maxBrillo=64;
    doble(f,181000);assert(f.maxBrillo==102&&f.objetivo.brillo==102);
    paso(f,301282);assert(f.objetivo.brillo==32);
    doble(f,302000);assert(f.maxBrillo==153&&f.objetivo.brillo==153);
    f.maxBrillo=255;doble(f,303000);assert(f.maxBrillo==13&&f.objetivo.brillo==13);
    std::puts("OK: menu de brillo real: 25->40->60, 100->5, sin cliente y caducidad de uso local.");
    std::puts("OK: Aplicacion.cpp real con dobles; clic en Inicio conserva reserva y despierta TFT, doble vincula, salvapantallas cierra y rearma, HID prioritario, menu navega, parada no rearma.");
}
