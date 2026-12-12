#include <cassert>
#include <cstdio>
#include "librerias/salvapantallas/OjoSauron.h"
int main(){
    unsigned negro=0,rayos=0;
    for(unsigned f=0;f<32;++f){
        for(int y=0;y<60;++y)for(int x=0;x<160;++x){
            auto c=OjoSauron::pixel(f,x,y,0);
            assert(c==OjoSauron::pixel(f+32,x,y,0));
            int dy=y-30,ax=x-80;if(ax<0)ax=-ax;
            int ay=dy<0?-dy:dy,ancho=7-ay*ay/75;
            if(ay<24&&ancho>=0&&ax<=ancho){assert(c==0);++negro;}
            if(ax>=12&&c==DibujoEscena::rgb(255,255,225))++rayos;
            if(x<4||x>=156)assert(c==0);
        }
    }
    assert(rayos>0); std::printf("OK: %u pixeles de grieta negra comprobados, %u pixeles de rayo detectados, 32 fases periodicas.\n",negro,rayos);
}
