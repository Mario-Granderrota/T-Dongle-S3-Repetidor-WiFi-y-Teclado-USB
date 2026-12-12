#pragma once
#include <stdint.h>

// Primitivas enteras para el arte pixelado; no dependen de la plataforma.
namespace DibujoEscena {
    struct Zona { unsigned x,y,w,h,periodo,fases; };
    inline constexpr uint16_t rgb(unsigned r,unsigned g,unsigned b){return uint16_t(((r&248)<<8)|((g&252)<<3)|(b>>3));}
    inline bool rect(int x,int y,int a,int b,int w,int h){return x>=a&&x<a+w&&y>=b&&y<b+h;}
    inline bool elipse(int x,int y,int a,int b,int rx,int ry){
        const int dx=x-a,dy=y-b;
        return dx>=-rx&&dx<=rx&&dy>=-ry&&dy<=ry&&dx*dx*ry*ry+dy*dy*rx*rx<=rx*rx*ry*ry;
    }
    inline int onda(unsigned n){const int v=int(n%16);return v<8?v:16-v;}
}
