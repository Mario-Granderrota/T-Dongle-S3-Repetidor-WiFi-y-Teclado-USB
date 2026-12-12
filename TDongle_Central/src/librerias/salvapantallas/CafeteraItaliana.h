#pragma once
#include "DibujoEscena.h"

class CafeteraItaliana final {
    // Coordenadas locales de una moka de aluminio octogonal, asa negra y pico.
    static uint16_t moka(int u,int v,uint16_t base){
        using namespace DibujoEscena;
        uint16_t c=base;
        if(rect(u,v,-21,-28,5,18)||rect(u,v,-18,-28,6,5)||rect(u,v,-18,-14,6,5))c=rgb(30,27,25);
        if(v>=-28&&v<=-16&&u>=-13&&u<=13){
            c=u<-8?rgb(111,118,123):u<4?rgb(219,225,222):u<9?rgb(164,172,175):rgb(111,118,123);
        }
        if(v>=-33&&v<-28&&u>=-13+( -28-v)/2&&u<=13-(-28-v)/2)c=rgb(185,191,191);
        if(rect(u,v,-3,-36,7,4))c=rgb(33,31,29);
        if(v>=-27&&v<=-22&&u>=13&&u<=18-(v+27)/2)c=rgb(190,195,193);
        if(v>=-16&&v<=-12&&u>=-9&&u<=9)c=rgb(87,92,95);
        if(v>=-12&&v<=0){const int a=9+(-v+12)/3;
            if(u>=-a&&u<=a)c=u<-8?rgb(112,121,128):u<3?rgb(222,224,220):u<9?rgb(164,172,175):rgb(106,114,120);
        }
        if(v==-1&&u>=-12&&u<=12)c=rgb(93,99,101);
        if(rect(u,v,4,-10,3,2))c=rgb(186,134,51); // valvula
        return c;
    }
public:
    static constexpr char TIPO='M';
    static constexpr DibujoEscena::Zona zona(){return {26,4,117,53,500,26};}
    static unsigned escena(unsigned f){return f<9?0:f<17?1:2;}
    static const char* rotulo(unsigned f){return escena(f)==0?"CAFE A FUEGO LENTO":escena(f)==1?"SIRVIENDO EL CAFE":"CAFE RECIEN HECHO";}
    static uint32_t ambiente(unsigned f){return f<9?0x804d24u:f<17?0xd38c42u:0xffc478u;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        uint16_t c=base;
        // Llama azul y vapor en el hornillo, despues la moka se levanta e inclina.
        if(f<9&&y>=41&&y<=44&&x>=42&&x<=66&&((x+int(f))%5)<3)c=y==44?rgb(40,100,255):rgb(95,210,255);
        int a=54,b=42;
        if(f>=9&&f<12){a=54+int(f-8)*11;b=42-int(f-8)*3;}
        else if(f>=12&&f<17){a=95;b=30;}
        else if(f>=17&&f<20){a=95-int(f-16)*12;b=30+int(f-16)*4;}
        int u=x-a,v=y-b;
        if(f>=12&&f<17){ // inclinacion a la derecha: rotacion inversa aproximada 45 grados
            const int dx=u,dy=v;u=(dx+dy)*181/256;v=(-dx+dy)*181/256;
        }
        c=moka(u,v,c);
        if(f>=12&&f<17&&y>=24&&y<=41&&x>=124-(y-24)/3&&x<=125-(y-24)/3&&((y+int(f))%6!=0))c=rgb(126,65,27);
        if(f>=13&&elipse(x,y,119,42,10,2))c=elipse(x,y,119,42,4,1)?rgb(204,146,78):rgb(113,56,25);
        if(f>=17&&y>=28&&y<40){for(int i=0;i<3;++i)if(x==113+i*6+(onda(unsigned(y)+f*2+unsigned(i*3))-4)/2)c=rgb(235,224,206);}
        if(f>=4&&f<9&&y>=4&&y<=8&&x==54+(onda(unsigned(y)+f)-4)/2)c=rgb(226,220,207);
        return c;
    }
};
