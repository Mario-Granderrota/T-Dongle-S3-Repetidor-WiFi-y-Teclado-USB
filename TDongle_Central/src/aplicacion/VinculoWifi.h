#pragma once
#include "../hardware/CriptoCanal.h"
#include "../librerias/Contrato.h"
// PBKDF2-HMAC-SHA256 incremental: no esperar al PC ni bloquear el ciclo de radio.
class VinculoWifi final {
    enum class Estado:uint8_t{Cerrado,Derivando,Esperando,Vinculado,Reservado};Estado estado_=Estado::Cerrado;
    CriptoCanal::Hmac derivacion;
    uint8_t u[32]{},t[32]{};unsigned iteracion=0,intentos=0;
    uint32_t desde=0,secuencia=0,generacion=0;unsigned origen=0;
    char pin_[11]{},nonce_[33]{},maestra[65]{},cliente[33]{},mac_[65]{},accion_[33]{};
    uint8_t aes_[32]{};
    char recuperacion_[65]{};
    static constexpr uint32_t RESERVA_MS=900000;
    struct Desafio {char texto[33]{};uint32_t desde=0,generacion=0;};
    Desafio desafios[2]{};uint32_t reservaDesde=0;
    void limpiarDesafios(){CriptoCanal::borrar(desafios,sizeof desafios);}
    Desafio* candidato(unsigned o){return o>=1&&o<=2?&desafios[o-1]:nullptr;}
public:
    bool activa()const{return estado_==Estado::Vinculado;}
    bool reservada()const{return estado_==Estado::Reservado;}
    bool preparada()const{return estado_==Estado::Esperando;}
    const char* estado()const{return activa()?"VINCULADO":reservada()?"REANUDABLE":preparada()?"CODIGO":estado_==Estado::Derivando?"PREPARANDO":"CERRADO";}
    const char* pin()const{return preparada()?pin_:"";}
    const char* nonce()const{return preparada()?nonce_:"-";}
    const uint8_t* aes()const{return aes_;}const char* mac()const{return mac_;}const char* accion()const{return accion_;}
    uint32_t recibida()const{return secuencia;}
    bool propietario(unsigned o,uint32_t g)const{return activa()&&o==origen&&g==generacion;}
    void contexto(char salida[66])const{snprintf(salida,66,"%s:%s",nonce_,cliente);}
    void cerrar(){
        derivacion.cerrar();CriptoCanal::borrar(pin_,sizeof pin_);CriptoCanal::borrar(maestra,sizeof maestra);
        CriptoCanal::borrar(recuperacion_,sizeof recuperacion_);CriptoCanal::borrar(aes_,sizeof aes_);CriptoCanal::borrar(mac_,sizeof mac_);CriptoCanal::borrar(accion_,sizeof accion_);
        CriptoCanal::borrar(u,sizeof u);CriptoCanal::borrar(t,sizeof t);estado_=Estado::Cerrado;secuencia=generacion=origen=0;
        limpiarDesafios();CriptoCanal::borrar(nonce_,sizeof nonce_);CriptoCanal::borrar(cliente,sizeof cliente);
    }
    bool abrir(uint32_t ahora){
        cerrar();static const char alfabeto[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
        // 32 simbolos: extraccion uniforme de cinco bits por caracter.
        for(unsigned i=0;i<10;++i){pin_[i]=alfabeto[esp_random()&31];}
        pin_[10]=0;
        uint8_t n[16];CriptoCanal::azar(n,sizeof n);Contrato::aHex(n,16,nonce_);CriptoCanal::borrar(n,sizeof n);
        if(!derivacion.iniciar(pin_)){cerrar();return false;}
        char sal[41];const int l=snprintf(sal,sizeof sal,"TD8:%s",nonce_);
        uint8_t primera[40];memcpy(primera,sal,size_t(l));primera[l]=0;primera[l+1]=0;primera[l+2]=0;primera[l+3]=1;
        if(!derivacion.calcular(primera,size_t(l)+4,u)){cerrar();return false;}
        memcpy(t,u,32);iteracion=1;intentos=0;desde=ahora;estado_=Estado::Derivando;return true;
    }
    void paso(uint32_t ahora,bool permitido,bool conectado){
        if(estado_==Estado::Cerrado)return;
        if(!permitido||((activa()||reservada())&&uint32_t(ahora-desde)>=ContratoComun::SEG_SESION_MS)){cerrar();return;}
        if(activa()&&!conectado){
            // La clave de recuperacion es independiente del MAC de trafico.
            CriptoCanal::borrar(aes_,sizeof aes_);CriptoCanal::borrar(accion_,sizeof accion_);CriptoCanal::borrar(mac_,sizeof mac_);
            CriptoCanal::borrar(nonce_,sizeof nonce_);CriptoCanal::borrar(cliente,sizeof cliente);
            secuencia=0;estado_=Estado::Reservado;reservaDesde=ahora;limpiarDesafios();
        }
        if(reservada()&&uint32_t(ahora-reservaDesde)>=RESERVA_MS){cerrar();return;}
        if(estado_==Estado::Derivando){
            for(unsigned i=0;i<128&&iteracion<ContratoComun::SEG_ITERACIONES;++i){uint8_t siguiente[32];if(!derivacion.calcular(u,32,siguiente)){cerrar();return;}memcpy(u,siguiente,32);for(unsigned j=0;j<32;++j)t[j]^=u[j];++iteracion;}
            if(iteracion==ContratoComun::SEG_ITERACIONES){Contrato::aHex(t,32,maestra);derivacion.cerrar();CriptoCanal::borrar(u,32);CriptoCanal::borrar(t,32);desde=ahora;estado_=Estado::Esperando;}
        }else if(preparada()&&uint32_t(ahora-desde)>=ContratoComun::SEG_VENTANA_MS)cerrar();
    }
    const char* ofrecerReanudacion(uint32_t ahora,unsigned o,uint32_t g){
        if(!reservada())return nonce();
        Desafio* d=candidato(o);if(!d||!g)return "-";
        if(d->texto[0]&&d->generacion==g&&uint32_t(ahora-d->desde)<10000)return d->texto;
        uint8_t azar[16];CriptoCanal::azar(azar,sizeof azar);Contrato::aHex(azar,sizeof azar,d->texto);CriptoCanal::borrar(azar,sizeof azar);
        d->generacion=g;d->desde=ahora;return d->texto;
    }
    const char* reanudar(uint32_t ahora,unsigned o,uint32_t g,const char* n,const char* prueba,char respuesta[65]){
        Desafio* d=candidato(o);
        if(!reservada()||!d||!g||!d->texto[0]||g!=d->generacion||uint32_t(ahora-d->desde)>=10000)return "REANUDACION_CADUCADA";
        uint8_t recibida[32]{},calculada[32]{};size_t l=0;
        if(!n||strlen(n)!=32||!Contrato::hex(n,recibida,16,l)||l!=16)return "NONCE_INVALIDO";
        char contextoNuevo[66],mensaje[100],nuevoMac[65],nuevaAccion[65];uint8_t nuevoAes[32];
        snprintf(contextoNuevo,sizeof contextoNuevo,"%s:%s",d->texto,n);
        snprintf(mensaje,sizeof mensaje,"TD13-R:%s",contextoNuevo);
        if(!prueba||strlen(prueba)!=64||!Contrato::hex(prueba,recibida,32,l)||l!=32||!CriptoCanal::hmac(recuperacion_,mensaje,calculada)||!CriptoCanal::iguales(recibida,calculada,32))return "REANUDACION_INVALIDA";
        snprintf(mensaje,sizeof mensaje,"TD13-R-ENC:%s",contextoNuevo);if(!CriptoCanal::hmac(recuperacion_,mensaje,nuevoAes))return "CRIPTO";
        snprintf(mensaje,sizeof mensaje,"TD13-R-MAC:%s",contextoNuevo);if(!CriptoCanal::hmac(recuperacion_,mensaje,calculada))return "CRIPTO";Contrato::aHex(calculada,32,nuevoMac);
        snprintf(mensaje,sizeof mensaje,"TD13-R-ACT:%s",contextoNuevo);if(!CriptoCanal::hmac(recuperacion_,mensaje,calculada))return "CRIPTO";Contrato::aHex(calculada,32,nuevaAccion);
        snprintf(mensaje,sizeof mensaje,"TD13-R-OK:%s",contextoNuevo);if(!CriptoCanal::hmac(recuperacion_,mensaje,calculada))return "CRIPTO";Contrato::aHex(calculada,32,respuesta);
        strcpy(nonce_,d->texto);strcpy(cliente,n);strcpy(mac_,nuevoMac);memcpy(accion_,nuevaAccion,32);accion_[32]=0;memcpy(aes_,nuevoAes,32);
        CriptoCanal::borrar(nuevoAes,sizeof nuevoAes);CriptoCanal::borrar(nuevoMac,sizeof nuevoMac);CriptoCanal::borrar(nuevaAccion,sizeof nuevaAccion);CriptoCanal::borrar(calculada,sizeof calculada);
        estado_=Estado::Vinculado;desde=ahora;origen=o;generacion=g;secuencia=0;limpiarDesafios();return nullptr;
    }
    const char* autenticar(uint32_t ahora,unsigned o,uint32_t g,const char* n,const char* prueba,char respuesta[65]){
        if(!preparada())return "ABRA_VINCULAR_EN_MENU";
        uint8_t recibida[32],esperada[32];size_t l=0;char mensaje[100];
        if(!n||strlen(n)!=32||!Contrato::hex(n,recibida,16,l)||l!=16)return "NONCE_INVALIDO";
        snprintf(mensaje,sizeof mensaje,"TD8-PAR:%s:%s",nonce_,n);
        const bool bien=prueba&&strlen(prueba)==64&&Contrato::hex(prueba,recibida,32,l)&&l==32&&CriptoCanal::hmac(maestra,mensaje,esperada)&&CriptoCanal::iguales(recibida,esperada,32);
        if(!bien){if(++intentos>=5)cerrar();return "CODIGO_INCORRECTO";}
        strcpy(cliente,n);char contexto_[66];contexto(contexto_);
        snprintf(mensaje,sizeof mensaje,"TD8-ENC:%s",contexto_);if(!CriptoCanal::hmac(maestra,mensaje,aes_)){cerrar();return "CRIPTO";}
        snprintf(mensaje,sizeof mensaje,"TD8-MAC:%s",contexto_);if(!CriptoCanal::hmac(maestra,mensaje,esperada)){cerrar();return "CRIPTO";}Contrato::aHex(esperada,32,mac_);
        snprintf(mensaje,sizeof mensaje,"TD8-ACT:%s",contexto_);if(!CriptoCanal::hmac(maestra,mensaje,esperada)){cerrar();return "CRIPTO";}char completa[65];Contrato::aHex(esperada,32,completa);memcpy(accion_,completa,32);accion_[32]=0;
        snprintf(mensaje,sizeof mensaje,"TD8-OK:%s",contexto_);if(!CriptoCanal::hmac(maestra,mensaje,esperada)){cerrar();return "CRIPTO";}Contrato::aHex(esperada,32,respuesta);
        snprintf(mensaje,sizeof mensaje,"TD14-RES:%s",contexto_);if(!CriptoCanal::hmac(maestra,mensaje,esperada)){cerrar();return "CRIPTO";}Contrato::aHex(esperada,32,recuperacion_);
        CriptoCanal::borrar(pin_,sizeof pin_);CriptoCanal::borrar(maestra,sizeof maestra);CriptoCanal::borrar(esperada,sizeof esperada);
        desde=ahora;origen=o;generacion=g;secuencia=0;estado_=Estado::Vinculado;return nullptr;
    }
    bool actividadReciente(uint32_t ahora)const{return activa()&&uint32_t(ahora-desde)<6000;}
    void actividadAutenticada(uint32_t ahora){if(activa())desde=ahora;}
    bool aceptarSecuencia(uint32_t n){if(!activa()||secuencia==UINT32_MAX||n!=secuencia+1)return false;secuencia=n;return true;}
};
