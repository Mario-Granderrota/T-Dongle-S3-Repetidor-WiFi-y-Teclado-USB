#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
// Cache de lo presentado, no del estado deseado. Una region contigua por fila.
// La fuente clasica GFX a tamano 1 ocupa 6 columnas por caracter.
class TramosTexto final {
    char presentados[8][26];
    uint16_t colores[8];
    uint8_t validas=0;
public:
    void invalidar(){validas=0;}
    template<class Dibujar> bool presentar(uint8_t fila,const char* texto,uint16_t color,Dibujar dibujar){
        if(fila>=8||!texto)return false;
        char nuevo[27];unsigned n=0;
        for(;n<26&&texto[n];++n){const unsigned char c=texto[n];nuevo[n]=c>=32&&c<=126?char(c):'?';}
        for(;n<26;++n)nuevo[n]=' ';
        nuevo[26]=0;
        unsigned primero=0,fin=26;const uint8_t bit=uint8_t(1u<<fila);
        if((validas&bit)&&colores[fila]==color){
            while(primero<26&&presentados[fila][primero]==nuevo[primero])++primero;
            if(primero==26)return false;
            while(fin>primero&&presentados[fila][fin-1]==nuevo[fin-1])--fin;
        }
        memcpy(presentados[fila],nuevo,26);colores[fila]=color;validas|=bit;
        nuevo[fin]=0;dibujar(fila,uint8_t(primero),nuevo+primero,color);return true;
    }
};
