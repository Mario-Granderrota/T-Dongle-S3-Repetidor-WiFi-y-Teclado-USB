#include <cassert>
#include <cstdio>
#include "librerias/salvapantallas/Familia.h"
#define Familia FamiliaAnterior
#include "FamiliaAnterior.h"
#undef Familia
int main(){
    const uint16_t ojos=DibujoEscena::rgb(48,34,32);
    unsigned total=0;
    for(unsigned f=0;f<48;++f){
        bool juego=f>=10&&f<30;
        int paso=juego?int((f-10)%10):0;
        int onda=paso<=5?paso:10-paso;
        int salto=juego?(f>=20?onda:onda/2):0;
        int centro=113+onda/2, fila=49-salto-24+5;
        unsigned cambios=0;
        for(int y=0;y<60;++y)for(int x=0;x<160;++x){
            uint16_t base=DibujoEscena::rgb(120,170,90);
            auto a=FamiliaAnterior::pixel(f,x,y,base), b=Familia::pixel(f,x,y,base);
            bool ojo=y==fila&&(x==centro-2||x==centro+2);
            if(ojo){assert(b==ojos); assert(a!=b);}
            else assert(a==b);
            cambios+=a!=b;
        }
        assert(cambios==2); total+=cambios;
    }
    printf("OK: 48 fases; %u cambios de pixel, exclusivamente los dos ojos de la hija pequena en cada fase; 460800 comparaciones.\n",total);
}
