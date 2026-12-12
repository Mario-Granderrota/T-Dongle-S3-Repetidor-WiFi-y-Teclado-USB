#pragma once
#include <stdint.h>
// Solo seis puntos de 3x3; sin heap, sin reloj ni dependencias de hardware.
class ArbolNavidad final {
public:
    struct Punto{uint8_t x,y;};
    static constexpr Punto puntos[6]={{79,15},{70,25},{87,27},{62,39},{79,40},{96,39}};
    static constexpr uint16_t colores[4]={0xffe0,0xf800,0x07ff,0xffff};
    static uint16_t color(unsigned fase,unsigned i){return colores[(fase+i)%4];}
    static uint32_t ambiente(unsigned fase){static constexpr uint32_t rgb[]={0xffb020,0xff3030,0x20bfff,0x80ff50};return rgb[fase%4];}
};
