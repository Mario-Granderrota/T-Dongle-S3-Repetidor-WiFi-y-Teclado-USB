#pragma once
#include "../librerias/TransferenciaPantalla.h"
#include "../librerias/salvapantallas/ArbolNavidad.h"
#include "../librerias/salvapantallas/BelenNavidad.h"
#include "../librerias/salvapantallas/HistoriasAnimadas.h"
#include "../librerias/AutorizacionLocal.h"
#include "../librerias/Contrato.h"
#include "../hardware/FirmaHID.h"
// Firmas internas por contenido dentro del canal vinculado AES/HMAC.
// Este servicio no llama al teclado ni cambia AP/STA o NAT.
class PantallaRemota final {
    enum class Estado:uint8_t{Reposo,Permiso,Armada,Recibiendo,Visible};
    Estado estado_=Estado::Reposo;
    TransferenciaPantalla contenido;
    AutorizacionLocal permiso;
    char clave_[33]{};
    uint32_t desde=0, actividad=0, duracion=0,tiempoVisible=0,ultimoPaso=0;
    unsigned intentos=0, siguienteFila_=0;
    BelenNavidad belenAnimacion; bool belen_=false;
    HistoriasAnimadas historiaAnimacion;
    bool arbol_=false;unsigned fase_=0;uint32_t cambioAnimacion_=0;bool animacionPendiente_=true;
    bool firma(const char* verbo,const char* args,const char* etiqueta){
        char mensaje[448];uint8_t mac[32];size_t n=0;
        const int l=snprintf(mensaje,sizeof mensaje,"TD1-TFT:%s:%s",verbo,args);
        const bool ok=l>0&&size_t(l)<sizeof mensaje&&etiqueta&&strlen(etiqueta)==64
            &&Contrato::hex(etiqueta,mac,sizeof mac,n)&&n==sizeof mac&&FirmaHID::verificar(clave_,mensaje,mac);
        FirmaHID::borrar(mensaje,sizeof mensaje);FirmaHID::borrar(mac,sizeof mac);
        if(!ok&&++intentos>=3)cancelar();
        return ok;
    }
public:
    bool habilitarSesion(uint32_t ahora,const char* clave){
        if(estado_==Estado::Recibiendo||!clave||strlen(clave)!=32)return false;
        cancelar();strcpy(clave_,clave);estado_=Estado::Armada;desde=actividad=ahora;intentos=0;return true;
    }
    void repintar(){siguienteFila_=0;animacionPendiente_=true;belenAnimacion.repintar();historiaAnimacion.repintar();}
    bool salvapantallas()const{return visible()&&duracion==0;}
    bool arbol()const{return visible()&&arbol_;}
    bool belen()const{return visible()&&belen_;}
    unsigned escenaBelen()const{return belenAnimacion.escena();}
    bool historia()const{return visible()&&historiaAnimacion.activa();}
    unsigned escenaHistoria()const{return historiaAnimacion.escena();}
    const char* rotuloHistoria()const{return historiaAnimacion.rotulo();}
    bool activa()const{return estado_!=Estado::Reposo;}
    bool visible()const{return estado_==Estado::Visible;}
    bool esperandoPermiso()const{return estado_==Estado::Permiso;}
    unsigned recibidos()const{return contenido.recibidos();}
    uint32_t colorMedio()const{return arbol()?ArbolNavidad::ambiente(fase_):belen()?belenAnimacion.ambiente():historia()?historiaAnimacion.ambiente():contenido.colorMedio();}
    const char* estado()const{
        switch(estado_){case Estado::Permiso:return "PERMISO";case Estado::Armada:return "ARMADA";
        case Estado::Recibiendo:return "RECIBIENDO";case Estado::Visible:return "VISIBLE";default:return "REPOSO";}
    }
    void cancelar(){FirmaHID::borrar(clave_,sizeof clave_);contenido.limpiar();permiso=AutorizacionLocal{};estado_=Estado::Reposo;}
    bool solicitar(uint32_t ahora){
        // Ruta heredada de ensayo; el protocolo usa habilitarSesion con ACT.
        if(activa())return false;
        permiso=AutorizacionLocal{};estado_=Estado::Permiso;desde=actividad=ahora;intentos=0;return true;
    }
    void paso(uint32_t ahora,bool habilitada,bool boton,bool enlace,bool mostrada=true){
        if(!activa())return;
        if(!habilitada||(!enlace&&!salvapantallas())){cancelar();return;}
        if(estado_==Estado::Visible){
            if(mostrada&&duracion)tiempoVisible+=uint32_t(ahora-ultimoPaso);
            ultimoPaso=ahora;
            if(boton||(duracion&&tiempoVisible>=duracion))cancelar();
            return;
        }
        if(estado_==Estado::Permiso){
            if(uint32_t(ahora-desde)>=30000){cancelar();return;}
            if(permiso.paso(ahora,true,boton)){
                uint8_t azar[16];for(unsigned i=0;i<4;++i){const uint32_t v=esp_random();memcpy(azar+i*4,&v,4);}
                Contrato::aHex(azar,sizeof azar,clave_);FirmaHID::borrar(azar,sizeof azar);
                estado_=Estado::Armada;desde=actividad=ahora;
            }
        }else if(uint32_t(ahora-desde)>=120000||(estado_==Estado::Recibiendo&&uint32_t(ahora-actividad)>=10000))cancelar();
    }
    const char* iniciar(uint32_t ahora,const char* tipo,const char* ms,const char* bytes,const char* mac){
        if(estado_!=Estado::Armada||uint32_t(ahora-desde)>=120000)return "TFT_NO_ARMADA";
        uint32_t tiempo=0,cantidad=0;
        if(!tipo||!tipo[0]||tipo[1]||(strcmp(tipo,"T")&&strcmp(tipo,"I")&&strcmp(tipo,"A")&&strcmp(tipo,"B")&&!HistoriasAnimadas::valida(tipo[0]))||!Contrato::entero(ms,tiempo,ContratoComun::TFT_DURACION_MAX_MS)||(tiempo<ContratoComun::TFT_DURACION_MIN_MS&&(tiempo!=0||!strcmp(tipo,"T")))
            ||!Contrato::entero(bytes,cantidad,TransferenciaPantalla::BYTES)||cantidad!=TransferenciaPantalla::BYTES)return "TFT_FORMATO";
        char args[80];const int n=snprintf(args,sizeof args,"%s %s %s",tipo,ms,bytes);
        if(n<0||size_t(n)>=sizeof args||!firma("INICIO",args,mac))return "TFT_FIRMA";
        if(!contenido.iniciar(cantidad)){cancelar();return "TFT_TAMANO";}
        duracion=tiempo;arbol_=!strcmp(tipo,"A");belen_=!strcmp(tipo,"B");historiaAnimacion.iniciar(tipo[0],ahora);fase_=0;cambioAnimacion_=ahora;animacionPendiente_=true;actividad=ahora;estado_=Estado::Recibiendo;return nullptr;
    }
    const char* bloque(uint32_t ahora,const char* posicion,const char* hex,const char* mac){
        if(estado_!=Estado::Recibiendo||uint32_t(ahora-desde)>=120000||uint32_t(ahora-actividad)>=10000)return "TFT_NO_RECIBIENDO";
        uint32_t p=0;uint8_t datos[TransferenciaPantalla::BLOQUE];size_t n=0;
        if(!Contrato::entero(posicion,p,TransferenciaPantalla::BYTES)||!Contrato::hex(hex,datos,sizeof datos,n))return "TFT_FORMATO";
        char args[400];const int usados=snprintf(args,sizeof args,"%s %s",posicion,hex);
        if(usados<0||size_t(usados)>=sizeof args)return "TFT_FORMATO";
        if(!firma("BLOQUE",args,mac))return "TFT_FIRMA";
        const bool ok=contenido.agregar(p,datos,n);FirmaHID::borrar(datos,sizeof datos);
        if(!ok){cancelar();return "TFT_SECUENCIA";}
        actividad=ahora;return nullptr;
    }
    const char* terminar(uint32_t ahora,const char* mac){
        if(estado_!=Estado::Recibiendo||uint32_t(ahora-desde)>=120000||uint32_t(ahora-actividad)>=10000)return "TFT_NO_RECIBIENDO";
        if(!firma("FIN","",mac))return "TFT_FIRMA";
        if(!contenido.terminar()){cancelar();return "TFT_INCOMPLETA";}
        FirmaHID::borrar(clave_,sizeof clave_);estado_=Estado::Visible;desde=ultimoPaso=ahora;tiempoVisible=0;siguienteFila_=0;belenAnimacion.iniciar(ahora);return nullptr;
    }
    // Cuatro filas por vuelta como maximo; sin bucle de imagen en la aplicacion.
    template<class Dibujar> void presentar(Dibujar dibujar){
        if(!visible())return;
        uint16_t fila[TransferenciaPantalla::ANCHO];
        for(unsigned n=0;n<4&&siguienteFila_<TransferenciaPantalla::ALTO;++n,++siguienteFila_){
            if(contenido.fila(siguienteFila_,fila))dibujar(siguienteFila_,fila);
        }
    }
    template<class Dibujar> void animar(uint32_t ahora,Dibujar dibujar){
        if(!arbol()||siguienteFila_<TransferenciaPantalla::ALTO)return;
        if(uint32_t(ahora-cambioAnimacion_)>=350){cambioAnimacion_=ahora;fase_=(fase_+1)%4;animacionPendiente_=true;}
        if(!animacionPendiente_)return;
        animacionPendiente_=false;
        for(unsigned i=0;i<6;++i){uint16_t pixels[9];for(auto& p:pixels)p=ArbolNavidad::color(fase_,i);const auto& punto=ArbolNavidad::puntos[i];dibujar(punto.x,punto.y,pixels);}
    }
    template<class Dibujar> void animarBelen(uint32_t ahora,Dibujar dibujar){
        if(belen()&&siguienteFila_>=TransferenciaPantalla::ALTO)belenAnimacion.paso(ahora,contenido,dibujar);
    }
    template<class Dibujar> void animarHistoria(uint32_t ahora,Dibujar dibujar){
        if(historia()&&siguienteFila_>=TransferenciaPantalla::ALTO)historiaAnimacion.paso(ahora,contenido,dibujar);
    }
    void fila(unsigned n,char* out)const{
        out[0]=0;
        if(n==0)snprintf(out,27,"PANTALLA REMOTA");
        else if(estado_==Estado::Permiso){if(n==1)snprintf(out,27,"Permitir imagen/mensaje?");if(n==2)snprintf(out,27,"BOOT 2 s y soltar");if(n==3)snprintf(out,27,"No escribe por USB");if(n==4)snprintf(out,27,"Caduca en 30 s");}
        else if(estado_==Estado::Armada){if(n==1)snprintf(out,27,"Clave SOLO pantalla:");if(n==2||n==3)snprintf(out,27,"%.16s",clave_+(n-2)*16);if(n==4)snprintf(out,27,"Introduce en PureBasic");if(n==5)snprintf(out,27,"Caduca en 120 s");}
        else if(estado_==Estado::Recibiendo){if(n==1)snprintf(out,27,"Recibiendo: %u/%u",recibidos(),TransferenciaPantalla::BYTES);}
        if(n==6)snprintf(out,27,"1 clic: cancelar");
    }
};
