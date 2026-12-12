#pragma once
#include <stdint.h>
#include <stddef.h>
#include "../librerias/Contrato.h"
#include "../hardware/ServidorTcp.h"
// Transporte TCP acotado: una conexion, un lector y una respuesta en vuelo.
// La aplicacion verifica la vinculacion y el canal cifrado antes de ejecutar ordenes.
class MonitorWifi final {
    ServidorTcp servidor;
    uint32_t ip_=0, mascara_=0, ultimo=0, intento=0, generacion_=0, aceptada=0;
    char salida[ContratoComun::MAX_RESPUESTA+2]{};
    size_t enviados=0, longitud=0;
    uint8_t entrada[512]{};
    size_t posicion=0, recibidos=0;
    Contrato::Linea linea;
    Contrato::Sesion sesion_;
    const char* causa_="NINGUNA";
    void cerrarCliente(const char* causa);
    void abrir(uint32_t ip,uint32_t ahora);
public:
    const char* causa()const{return causa_;}
    bool escuchando()const{return servidor.abierto();}
    using Atender=void(*)(void*,Contrato::Orden&,uint32_t);
    void cerrar(const char* causa="INTERFAZ");
    void paso(uint32_t ip,uint32_t ahora,void* contexto,Atender atender,uint32_t mascara=0,bool propietario=false);
    uint32_t conexion()const{return servidor.conectado()?generacion_:0;}
    Contrato::Sesion& sesion(){return sesion_;}
    void responder(uint32_t id,bool ok,const char* texto);
};
