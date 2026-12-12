#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "ContratoGenerado.h"
// TFT-02 / ARQ-01: contenedor reutilizable, sin radio, USB, reloj ni criptografia.
// RGB565 en orden de red. La cabecera y el pie de la TFT quedan reservados.
class TransferenciaPantalla final {
public:
    static constexpr unsigned ANCHO=ContratoComun::TFT_ANCHO, ALTO=ContratoComun::TFT_ALTO, BYTES=ANCHO*ALTO*2, BLOQUE=ContratoComun::TFT_BLOQUE;
private:
    uint8_t datos_[BYTES]{};
    unsigned recibidos_=0;
    uint32_t sumaR=0,sumaG=0,sumaB=0;
    bool iniciada_=false, completa_=false;
public:
    void limpiar(){memset(datos_,0,sizeof datos_);recibidos_=0;sumaR=sumaG=sumaB=0;iniciada_=completa_=false;}
    bool iniciar(unsigned cantidad){if(cantidad!=BYTES)return false;limpiar();iniciada_=true;return true;}
    bool agregar(unsigned posicion,const uint8_t* datos,size_t n){
        if(!iniciada_||completa_||!datos||!n||n>BLOQUE||posicion!=recibidos_||n>BYTES-recibidos_)return false;
        const unsigned anterior=recibidos_;memcpy(datos_+recibidos_,datos,n);recibidos_+=unsigned(n);
        // Aceptar incluso bloques impares, acumulando solo parejas nuevas.
        for(unsigned p=anterior&~1u;p+1<recibidos_;p+=2){const uint16_t color=uint16_t(datos_[p])<<8|datos_[p+1];sumaR+=(color>>11)&31;sumaG+=(color>>5)&63;sumaB+=color&31;}
        return true;
    }
    bool terminar(){if(!iniciada_||completa_||recibidos_!=BYTES)return false;completa_=true;return true;}
    unsigned recibidos()const{return recibidos_;}
    bool completa()const{return completa_;}
    uint32_t colorMedio()const{
        if(!completa_)return 0;
        constexpr unsigned pixeles=ANCHO*ALTO;
        return ((sumaR*255/(pixeles*31))<<16)|((sumaG*255/(pixeles*63))<<8)|(sumaB*255/(pixeles*31));
    }
    bool fila(unsigned y,uint16_t* destino)const{
        if(!completa_||y>=ALTO||!destino)return false;
        for(unsigned x=0;x<ANCHO;++x){const unsigned p=(y*ANCHO+x)*2;destino[x]=uint16_t(datos_[p])<<8|datos_[p+1];}
        return true;
    }
};
