#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
// Buzon de estados visuales: coalescencia por fila (no eventos ni datagramas).
// Prioriza fila 0; el resto se atiende en orden. Una sola escritura por paso.
// Instancia de uso cooperativo, no requiere mutex.
class LineasPendientes final {
    char textos[8][27]{};
    uint16_t colores[8]{};
    uint8_t validas=0,pendientes=0;
public:
    void invalidar(){validas=pendientes=0;}
    bool actualizar(uint8_t f,const char* texto,uint16_t color){
        if(f>=8||!texto)return false;
        char nuevo[27];size_t n=0;
        while(n<26&&texto[n]){nuevo[n]=texto[n];++n;}nuevo[n]=0;
        const uint8_t bit=uint8_t(1u<<f);
        if((validas&bit)&&colores[f]==color&&!strcmp(textos[f],nuevo))return false;
        memcpy(textos[f],nuevo,n+1);colores[f]=color;validas|=bit;pendientes|=bit;return true;
    }
    template<class Escribir> bool presentar(Escribir escribir){
        if(!pendientes)return false;
        for(uint8_t f=0;f<8;++f){const uint8_t bit=uint8_t(1u<<f);
            if(pendientes&bit){escribir(f,textos[f],colores[f]);pendientes&=uint8_t(~bit);return true;}
        }
        return false;
    }
};
