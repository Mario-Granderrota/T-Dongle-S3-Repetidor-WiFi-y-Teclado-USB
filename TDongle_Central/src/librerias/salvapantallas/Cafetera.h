#pragma once
#include "DibujoEscena.h"

class Cafetera final {
public:
    static constexpr char TIPO='K';
    static constexpr DibujoEscena::Zona zona(){return {63,12,39,32,650,18};}
    static unsigned escena(unsigned f){return f<2?0:f<10?1:2;}
    static const char* rotulo(unsigned f){return escena(f)==0?"PREPARANDO CAFE":escena(f)==1?"UN CAFE RICO":"CAFE RECIEN HECHO";}
    static uint32_t ambiente(unsigned f){return f<10?0xa35d24:0xffc478;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        // Goteo, extraccion, crema y vapor, con una pausa antes de repetir.
        if(f>=2&&f<10&&x>=76&&x<=78&&y>=29&&y<=40&&((unsigned(y)+f)%5!=0||f>3))return rgb(126,65,27);
        if(f>=3&&elipse(x,y,77,41,11,2)){
            if(f>=10&&elipse(x,y,77,41,5,1))return rgb(224,167,90);
            return rgb(108+f*4,55+f*3,26);
        }
        if(f>=9){
            for(int i=0;i<3;++i){const int a=70+i*8;const int limite=35-int((f-9)*2);if(y>=limite&&y<37&&x==a+(onda(unsigned(y)+f*2+unsigned(i*3))-4)/2)return rgb(219,219,204);}
        }
        if(rect(x,y,96,12,5,3))return f<2?rgb(215,51,24):f<10?rgb(255,182,32):rgb(65,219,115);
        return base;
    }
};
