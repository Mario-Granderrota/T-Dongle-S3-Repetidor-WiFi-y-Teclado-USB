#pragma once
#include <stdint.h>
// Periodo fijo en compilacion: sin tablas, callbacks ni asignacion dinamica.
// Conserva el tiempo transcurrido modulo 2^32; no acumula ejecuciones atrasadas.
template<uint32_t Periodo> class Temporizador {
    static_assert(Periodo>0 && Periodo<0x80000000u,"Periodo fuera de rango");
    uint32_t anterior=0;
    bool ejecutado=false;
public:
    bool vence(uint32_t ahora,bool inmediato=false){
        if(!(inmediato&&!ejecutado)&&uint32_t(ahora-anterior)<Periodo)return false;
        anterior=ahora;ejecutado=true;return true;
    }
    void reiniciar(uint32_t ahora){anterior=ahora;ejecutado=true;}
};
