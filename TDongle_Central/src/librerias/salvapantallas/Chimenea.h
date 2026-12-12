#pragma once
#include "DibujoEscena.h"

class Chimenea final {
public:
    static constexpr char TIPO='C';
    static constexpr DibujoEscena::Zona zona(){return {54,18,53,28,220,16};}
    static unsigned escena(unsigned){return 0;}
    static const char* rotulo(unsigned){return "CALOR DE HOGAR";}
    static uint32_t ambiente(unsigned f){return f%3?0xff6020:0xc4350d;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        // Tres lenguas de fuego con alturas y desplazamientos distintos.
        uint16_t c=base;
        for(int i=0;i<3;++i){
            const int a=65+i*15, h=16+onda(f+unsigned(i*5)), dy=44-y;
            const int centro=a+(onda(f+unsigned(i*3)+unsigned(dy<0?0:dy/3))-4)/2;
            const int ancho=(h-dy)*8/h+1;
            if(dy>=0&&dy<=h&&x>=centro-ancho&&x<=centro+ancho)c=rgb(190,44,12);
            if(dy>=0&&dy<=h-4&&x>=centro-ancho/2&&x<=centro+ancho/2)c=rgb(255,132+unsigned(i)*24,20);
            if(elipse(x,y,a,41,4,4))c=rgb(255,229,105);
        }
        for(int i=0;i<4;++i){const int e=int((f*3+unsigned(i*7))%19);if(x==61+i*12+onda(f+unsigned(i))/2&&y==39-e)c=rgb(255,190,69);}
        return c;
    }
};
