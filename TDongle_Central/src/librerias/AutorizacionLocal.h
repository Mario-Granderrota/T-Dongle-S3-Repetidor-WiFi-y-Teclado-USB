#pragma once
#include <stdint.h>

// EOO: instancia de tamano fijo, sin dependencia Arduino ni USB.
// La autorizacion solo se concede una vez por periodo USB disponible.
class AutorizacionLocal final {
public:
    enum class Estado : uint8_t { SinUSB, EsperaLibre, Listo, Pulsado, Soltar, Concedido };
private:
    Estado estado_=Estado::SinUSB;
    uint32_t desdeUSB_=0, desdeCambio_=0, desdePulsacion_=0;
    bool muestra_=false;
    static uint32_t tiempo(uint32_t ahora,uint32_t desde){return ahora-desde;}
public:
    static constexpr uint32_t ESTABILIZAR_USB=2000;
    static constexpr uint32_t REBOTE=60;
    static constexpr uint32_t MANTENER=1500;
    Estado estado() const {return estado_;}
    bool paso(uint32_t ahora,bool disponible,bool pulsado){
        if(!disponible){estado_=Estado::SinUSB;return false;}
        if(estado_==Estado::SinUSB){
            estado_=Estado::EsperaLibre;desdeUSB_=desdeCambio_=ahora;muestra_=pulsado;
            return false;
        }
        if(estado_==Estado::Concedido)return false;
        if(pulsado!=muestra_){muestra_=pulsado;desdeCambio_=ahora;}
        const bool estable=tiempo(ahora,desdeCambio_)>=REBOTE;
        switch(estado_){
        case Estado::EsperaLibre:
            if(!muestra_&&estable&&tiempo(ahora,desdeUSB_)>=ESTABILIZAR_USB)estado_=Estado::Listo;
            break;
        case Estado::Listo:
            if(muestra_&&estable){desdePulsacion_=desdeCambio_;estado_=Estado::Pulsado;}
            break;
        case Estado::Pulsado:
            if(!muestra_){
                // No conceder por una liberacion precoz ni por un salto del reloj.
                if(estable)estado_=Estado::Listo;
            }else if(estable&&tiempo(ahora,desdePulsacion_)>=MANTENER)estado_=Estado::Soltar;
            break;
        case Estado::Soltar:
            if(!muestra_&&estable){estado_=Estado::Concedido;return true;}
            break;
        default: break;
        }
        return false;
    }
};
