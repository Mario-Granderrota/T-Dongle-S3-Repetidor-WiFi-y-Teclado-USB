#pragma once
#include "../hardware/TecladoHID.h"
#include "../librerias/TextoRemoto.h"
#include "../librerias/EmisionSecuencia.h"
// Documento completo validado y retenido en RAM fija. BOOT autoriza una sola emision.
// Se decodifica un caracter por tramo; no se reserva una tabla de pulsos por documento.
class TecladoLocal final {
    enum class Estado:uint8_t{Reposo,Recibiendo,EsperaBoot,Escribiendo,Terminado,Cancelado,Caducado,Error};
    TecladoHID usb;TextoRemoto fragmento;EmisionSecuencia emision;
    char documento[32769]{};unsigned bytes=0,posicion=0,emitidos=0,pulsosCompletos=0,ritmo=20;
    Estado estado_=Estado::Reposo;
    bool iniciado=false,neutro=true,conectado=false,rearmar=false;
    unsigned esperados=0,recibidos=0;uint32_t ultimoListo=0,desde=0,actividad=0,ultimoControl=0;
    bool disponible()const{return iniciado&&conectado&&usb.disponible()&&!neutro;}
    void limpiarTexto(){memset(documento,0,bytes);fragmento.limpiar();bytes=posicion=0;}
    bool siguiente(uint32_t ahora){
        if(posicion>=bytes)return false;
        const uint8_t c=uint8_t(documento[posicion]);const unsigned n=c<128?1:c<0xE0?2:3;
        if(n>bytes-posicion)return false;
        char hex[7]{};Contrato::aHex(reinterpret_cast<const uint8_t*>(documento+posicion),n,hex);
        if(!fragmento.preparar(hex)||!emision.preparar(fragmento.pulsos(),fragmento.cantidad()))return false;
        emision.intervalo(ritmo);if(!emision.iniciar(ahora,true))return false;
        posicion+=n;return true;
    }
public:
    static constexpr unsigned MAX_CARACTERES=32768,MAX_BYTES=32768;
    static constexpr uint32_t ESPERA_BOOT_MS=60000;
    bool iniciar(){iniciado=usb.iniciar();return iniciado;}
    bool escribiendo()const{return estado_==Estado::Escribiendo;}
    bool pendiente()const{return estado_==Estado::EsperaBoot;}
    bool ocupado()const{return estado_==Estado::Recibiendo||pendiente()||escribiendo();}
    bool consumirInicio(){const bool r=rearmar;rearmar=false;return r;}
    void mantener(uint32_t ahora){if(ocupado())ultimoControl=ahora;}
    void cancelar(){
        if(ocupado()){if(escribiendo()){pulsosCompletos+=unsigned(emision.pulsacionesCompletas());emision.cancelar();neutro=true;}estado_=Estado::Cancelado;}
        limpiarTexto();rearmar=false;
    }
    unsigned caracteres()const{return recibidos;}unsigned completados()const{return emitidos;}
    unsigned bytesCargados()const{return bytes;}unsigned intervaloActual()const{return ritmo;}
    unsigned segundos(uint32_t ahora)const{
        const uint32_t transcurrido=uint32_t(ahora-desde);
        return pendiente()&&transcurrido<ESPERA_BOOT_MS?unsigned((ESPERA_BOOT_MS-transcurrido+999)/1000):0;
    }
    const char* comenzar(uint32_t ahora,unsigned total,unsigned intervalo=20){
        if(!disponible())return "USB_NO_LISTO";
        if(ocupado())return "HID_OCUPADO";
        if(!total||total>MAX_CARACTERES)return "TEXTO_TAMANO";
        if(intervalo!=8&&intervalo!=20&&intervalo!=40)return "HID_RITMO";
        limpiarTexto();esperados=total;recibidos=emitidos=pulsosCompletos=0;ritmo=intervalo;
        desde=actividad=ahora;estado_=Estado::Recibiendo;return nullptr;
    }
    const char* agregar(uint32_t ahora,unsigned offset,const char* hex){
        if(estado_!=Estado::Recibiendo)return "HID_NO_RECIBIENDO";
        if(uint32_t(ahora-actividad)>=10000||uint32_t(ahora-desde)>=300000){cancelar();return "HID_CADUCADO";}
        uint8_t datos[192];size_t n=0;
        if(offset!=recibidos||!fragmento.preparar(hex)||recibidos+fragmento.caracteres()>esperados||!Contrato::hex(hex,datos,sizeof datos,n)||n>MAX_BYTES-bytes){cancelar();return "HID_SECUENCIA";}
        memcpy(documento+bytes,datos,n);bytes+=unsigned(n);documento[bytes]=0;
        recibidos+=fragmento.caracteres();fragmento.limpiar();memset(datos,0,sizeof datos);actividad=ahora;return nullptr;
    }
    const char* sellar(uint32_t ahora){
        if(estado_!=Estado::Recibiendo)return "HID_NO_RECIBIENDO";
        if(recibidos!=esperados||!bytes){cancelar();return "HID_INCOMPLETO";}
        estado_=Estado::EsperaBoot;desde=ahora;rearmar=true;return nullptr;
    }
    bool confirmar(uint32_t ahora){
        if(!pendiente()||uint32_t(ahora-desde)>=ESPERA_BOOT_MS||!disponible())return false;
        posicion=emitidos=pulsosCompletos=0;
        if(!siguiente(ahora)){cancelar();return false;}
        estado_=Estado::Escribiendo;desde=ultimoControl=ahora;return true;
    }
    void paso(uint32_t ahora,bool boton,bool seguro,bool enlace){
        const bool conectadoAhora=iniciado&&usb.disponible();
        if(!conectadoAhora){cancelar();conectado=false;neutro=true;return;}
        if(!conectado){conectado=true;neutro=true;ultimoListo=ahora;}
        if(usb.listo())ultimoListo=ahora;
        if(neutro&&usb.listo()&&usb.enviar(0,0))neutro=false;
        if(!ocupado())return;
        if(!seguro||!enlace){cancelar();return;}
        if(escribiendo()&&uint32_t(ahora-ultimoControl)>=10000){cancelar();estado_=Estado::Caducado;return;}
        if((pendiente()&&uint32_t(ahora-desde)>=ESPERA_BOOT_MS)||
           (estado_==Estado::Recibiendo&&(uint32_t(ahora-actividad)>=10000||uint32_t(ahora-desde)>=300000))){cancelar();estado_=Estado::Caducado;return;}
        if(!escribiendo())return;
        emision.paso(ahora,!boton&&uint32_t(ahora-ultimoListo)<1000&&uint32_t(ahora-desde)<7200000,true,usb.listo()&&!neutro,[this](uint8_t m,uint8_t k){return usb.enviar(m,k);});
        using E=EmisionSecuencia::Estado;
        if(emision.estado()==E::Terminado){
            pulsosCompletos+=unsigned(emision.pulsacionesCompletas());++emitidos;
            if(emitidos==recibidos){estado_=Estado::Terminado;limpiarTexto();}
            else if(!siguiente(ahora)){estado_=Estado::Error;neutro=true;limpiarTexto();}
        }else if(emision.estado()==E::Cancelado||emision.estado()==E::Error){
            pulsosCompletos+=unsigned(emision.pulsacionesCompletas());estado_=emision.estado()==E::Error?Estado::Error:Estado::Cancelado;neutro=true;limpiarTexto();
        }
    }
    const char* estado()const{
        if(!iniciado)return "ERROR_USB";
        if(!conectado||neutro)return "ESPERA_USB";
        switch(estado_){
            case Estado::Recibiendo:return "RECIBIENDO";case Estado::EsperaBoot:return "ESPERA_BOOT";
            case Estado::Escribiendo:return "ESCRIBIENDO";case Estado::Terminado:return "FIN_INFORMES";
            case Estado::Cancelado:return "CANCELADO";case Estado::Caducado:return "CADUCADO";case Estado::Error:return "ERROR";default:return "LISTO";
        }
    }
    unsigned pulsaciones()const{return pulsosCompletos+(escribiendo()?unsigned(emision.pulsacionesCompletas()):0);}
};
