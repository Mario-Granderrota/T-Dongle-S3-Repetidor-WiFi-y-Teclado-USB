#pragma once
#include <stdint.h>
#include <stddef.h>
// Frontera lwIP. No conoce TD1, teclas, sesiones ni estado del repetidor.
// Descriptores propios; un cliente y una escucha. Operaciones no bloqueantes.
class ServidorTcp final {
    int escucha=-1, cliente=-1;
public:
    bool abierto()const{return escucha>=0;}
    bool conectado()const{return cliente>=0;}
    bool abrir(uint32_t ip,uint16_t puerto);
    // 1=cliente nuevo, 0=sin cliente admisible, -1=error de escucha.
    int aceptar(uint32_t ip,uint32_t mascara);
    // Positivo=bytes, 0=sin progreso, -1=desconexion/error definitivo.
    int leer(uint8_t* datos,size_t cap);
    int escribir(const char* datos,size_t n);
    void cerrarCliente();
    void cerrar();
};
