#pragma once
#include "DibujoEscena.h"

class Playa final {
public:
    static constexpr char TIPO='P';
    static constexpr DibujoEscena::Zona zona(){return {30,26,99,23,240,16};}
    static unsigned escena(unsigned){return 0;}
    static const char* rotulo(unsigned){return "OLAS EN LA PLAYA";}
    static uint32_t ambiente(unsigned f){return f%2?0x2da9c0:0x257dba;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        for(unsigned i=0;i<3;++i){
            const int altura=29+int(i)*8+(onda(unsigned(x/3)+f+i*4)-4)/2;
            if(y==altura&&((unsigned(x)+f*2+i*7)%27)<21)return i==2?rgb(232,249,230):rgb(124,218,220);
            if(y==altura+1&&((unsigned(x)+f+i*5)%27)<14)return rgb(76,174,186);
        }
        const int borde=46+(onda(unsigned(x/4)+f)-4)/2;
        if(y==borde&&((unsigned(x)+f)%19)<15)return rgb(247,248,219);
        if(y<borde&&y>=46)return rgb(84,181,177);
        if(y>=borde&&y<49)return rgb(189,171,120);
        return base;
    }
};
