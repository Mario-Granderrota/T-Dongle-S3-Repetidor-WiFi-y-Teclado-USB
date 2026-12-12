#include "MonitorWifi.h"
#include <string.h>
#include <lwip/sockets.h>
void MonitorWifi::cerrarCliente(const char* causa){
    if(!servidor.conectado())return;
    causa_=causa;servidor.cerrarCliente();
    enviados=longitud=posicion=recibidos=0;linea.limpiar();sesion_.cerrar();
    memset(salida,0,sizeof salida);memset(entrada,0,sizeof entrada);
}
void MonitorWifi::cerrar(const char* causa){cerrarCliente(causa);servidor.cerrar();ip_=mascara_=0;}
void MonitorWifi::abrir(uint32_t ip,uint32_t ahora){
    intento=ahora;
    if(!servidor.abrir(ip,ContratoComun::PUERTO_MONITOR))return;
    ip_=ip;
}
void MonitorWifi::responder(uint32_t id,bool ok,const char* texto){
    if(!servidor.conectado()||longitud)return;
    const int n=snprintf(salida,sizeof salida,"TD1 %lu %s %s\n",(unsigned long)id,ok?"OK":"ERR",texto);
    if(n<=0||size_t(n)>=sizeof salida){cerrarCliente("RESPUESTA");return;}
    longitud=size_t(n);enviados=0;
}
void MonitorWifi::paso(uint32_t ip,uint32_t ahora,void* contexto,Atender atender,uint32_t mascara,bool propietario){
    if(!ip){cerrar();return;}
    if(ip_&&(ip_!=ip||mascara_!=mascara))cerrar();
    mascara_=mascara;
    if(!servidor.abierto()){if(uint32_t(ahora-intento)>=1000)abrir(ip,ahora);return;}
    if(!servidor.conectado()){
        // AP /24; STA usa la mascara real. El filtro no autentica identidad.
        const int nuevo=servidor.aceptar(ip,mascara?ntohl(mascara):0xffffff00u);
        if(nuevo<0)cerrar();else if(nuevo>0){ultimo=aceptada=ahora;if(++generacion_==0)++generacion_;}
        return;
    }
    const uint32_t edad=uint32_t(ahora-aceptada);
    // HOLA no acredita identidad y no puede prolongar indefinidamente una plaza TCP.
    if(uint32_t(ahora-ultimo)>=30000u){cerrarCliente("INACTIVIDAD");return;}
    if(!propietario&&(edad>=60000u||(!sesion_.vigente(ahora)&&edad>=5000u))){cerrarCliente("SIN_AUTORIZAR");return;}
    if(longitud){
        const int n=servidor.escribir(salida+enviados,longitud-enviados);
        if(n>0){enviados+=size_t(n);if(enviados==longitud){enviados=longitud=0;} }
        else if(n<0)cerrarCliente("ENVIO");
        return;
    }
    // Procesar una sola trama; TCP puede agrupar varias. Conservar su sufijo.
    // Limite estricto de trabajo por iteracion; no se acumulan mensajes.
    if(posicion==recibidos){
        const int n=servidor.leer(entrada,sizeof entrada);
        if(n<=0){if(n<0)cerrarCliente("LECTURA");return;}
        posicion=0;recibidos=size_t(n);
    }
    while(posicion<recibidos){
        const int resultado=linea.recibir(entrada[posicion++]);
        if(resultado==0)continue;
        if(resultado<0){responder(0,false,"TRAMA");return;}
        Contrato::Orden o;
        if(!Contrato::analizar(linea.texto(),o)){responder(0,false,"TRAMA");linea.limpiar();return;}
        const auto cmd=ContratoComun::identificar(o.verbo,o.n);
        if(!ContratoComun::monitorPermitido(cmd)){responder(o.id,false,"SOLO_LECTURA");}
        else {ultimo=ahora;atender(contexto,o,ahora);}
        linea.limpiar();return;
    }
}
