#pragma once
#include "CorpusPrueba.h"
// Instancia fija. Una pulsacion o liberacion por paso, sin cola ni heap.
class EmisionSecuencia final {
public:
    enum class Estado : uint8_t { Preparado, EnCurso, Terminado, Cancelado, Error };
    static constexpr uint32_t INTERVALO=40;
private:
    Estado estado_=Estado::Preparado;
    size_t indice_=0;
    bool liberar_=false;
    uint32_t ultimo_=0;
    uint32_t intervalo_=INTERVALO;
    const PulsacionPrueba* secuencia_=PULSACIONES_PRUEBA;
    size_t cantidad_=NUM_PULSACIONES;
public:
    Estado estado() const { return estado_; }
    void intervalo(uint32_t valor){if(valor==8||valor==20||valor==40)intervalo_=valor;}
    size_t pulsacionesCompletas() const {return indice_;}
    // El propietario conserva el buffer hasta que termine la emision.
    bool preparar(const PulsacionPrueba* datos,size_t n){
        if(!datos||!n||estado_==Estado::EnCurso)return false;
        secuencia_=datos;cantidad_=n;indice_=0;liberar_=false;estado_=Estado::Preparado;return true;
    }
    void cancelar(){if(estado_==Estado::EnCurso)estado_=Estado::Cancelado;}
    bool iniciar(uint32_t ahora, bool permiso){
        if(!permiso||estado_!=Estado::Preparado)return false;
        ultimo_=ahora;estado_=Estado::EnCurso;return true;
    }
    template<class Enviar>
    void paso(uint32_t ahora,bool permiso,bool usb,bool listo,Enviar enviar){
        if(estado_!=Estado::EnCurso)return;
        if(!permiso||!usb){estado_=Estado::Cancelado;return;}
        if(!listo||uint32_t(ahora-ultimo_)<intervalo_)return;
        ultimo_=ahora;
        if(liberar_){
            if(!enviar(0,0)){estado_=Estado::Error;return;}
            liberar_=false;
            if(++indice_==cantidad_)estado_=Estado::Terminado;
        }else{
            const auto& p=secuencia_[indice_];
            if(!enviar(p.modificador,p.tecla)){estado_=Estado::Error;return;}
            liberar_=true;
        }
    }
};
