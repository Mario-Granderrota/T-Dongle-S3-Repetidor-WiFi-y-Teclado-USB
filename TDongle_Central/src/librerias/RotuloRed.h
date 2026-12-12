#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
// Ventana de 26 columnas, pausa de lectura y desplazamiento sin cortar UTF-8.
// La fuente clasica representa como '?' los caracteres fuera de ASCII.
class RotuloRed final {
public:
    static void formar(const char* texto,uint32_t ahora,char* salida,size_t capacidad){
        if(!salida||!capacidad)return;
        char glifos[33]{};unsigned n=0;
        if(texto)for(size_t i=0;texto[i]&&n<32;){
            const unsigned char c=texto[i++];
            if(c<128)glifos[n++]=c>=32?char(c):'?';
            else {glifos[n++]='?';while((static_cast<unsigned char>(texto[i])&0xC0)==0x80)++i;}
        }
        unsigned posicion=0;
        if(n>26){const unsigned recorrido=n-26;const uint32_t duracion=4000u+recorrido*400u;
            const uint32_t fase=ahora%duracion;if(fase>2000)posicion=unsigned((fase-2000)/400);if(posicion>recorrido)posicion=recorrido;
        }
        const size_t cantidad=n-posicion<26?n-posicion:26;const size_t copiar=cantidad<capacidad-1?cantidad:capacidad-1;
        memcpy(salida,glifos+posicion,copiar);salida[copiar]=0;
    }
};
