#pragma once
#include "DibujoEscena.h"

class Jardin final {
public:
    static constexpr char TIPO='J';
    static constexpr DibujoEscena::Zona zona(){return {25,3,111,40,420,24};}
    static unsigned escena(unsigned f){return f<6?0:1;}
    static const char* rotulo(unsigned f){return escena(f)==0?"EL JARDIN DESPIERTA":"FLORES Y MARIPOSAS";}
    static uint32_t ambiente(unsigned f){return f%2?0xf9a0be:0x77bd76;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        const int centros[]={39,64,91,119}, alturas[]={31,22,32,25};
        const uint16_t colores[]={rgb(249,100,150),rgb(255,207,54),rgb(169,132,244),rgb(250,119,60)};
        uint16_t c=base;
        for(int i=0;i<4;++i){
            const int a=centros[i],b=alturas[i];const unsigned progreso=(f+unsigned(i*2))%24;
            const int r=progreso<5?2+int(progreso)/2:progreso<19?5:3;
            if(elipse(x,y,a-r,b,r,r)||elipse(x,y,a+r,b,r,r)||elipse(x,y,a,b-r,r,r)||elipse(x,y,a,b+r,r,r))c=colores[i];
            if(elipse(x,y,a,b,3,3))c=rgb(255,234,141);
        }
        const int bx=31+int(f<12?f:24-f)*8,by=9+onda(f)/2,w=f%2?4:2;
        if(elipse(x,y,bx-w,by,w,3)||elipse(x,y,bx+w,by,w,3))c=rgb(255,174,65);
        if(rect(x,y,bx,by-3,1,7))c=rgb(64,46,74);
        return c;
    }
};
