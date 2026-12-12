#pragma once
#include "VinculoWifi.h"
// Encrypt-then-MAC: AES-256-CBC/PKCS7 y HMAC-SHA256 sobre contexto, id y contador.
// Los buffers pertenecen a la instancia; no se acumulan tramas ni se usa heap propio.
class CodecCanal final {
    uint8_t entrada[1312]{},salida[1312]{},iv[16]{};
    char hex_[2593]{},firmada[2850]{};
    bool firmar(VinculoWifi& v,char direccion,uint32_t id,uint32_t seq,const char* ivhex,const char* datos,uint8_t mac[32]){
        char contexto[66];v.contexto(contexto);
        const int n=snprintf(firmada,sizeof firmada,"TD8:%c:%s:%lu:%lu:%s:%s",direccion,contexto,(unsigned long)id,(unsigned long)seq,ivhex,datos);
        return n>0&&size_t(n)<sizeof firmada&&CriptoCanal::hmac(v.mac(),firmada,mac);
    }
public:
    void limpiar(){CriptoCanal::borrar(entrada,sizeof entrada);CriptoCanal::borrar(salida,sizeof salida);}
    // La aplicacion conserva la salida descifrada solo hasta ejecutar la orden.
    class Trabajo final {CodecCanal& obj;public: explicit Trabajo(CodecCanal& c):obj(c){} ~Trabajo(){obj.limpiar();} Trabajo(const Trabajo&)=delete;Trabajo& operator=(const Trabajo&)=delete;};
    char* descifrar(VinculoWifi& v,uint32_t id,const char* contador,const char* ivhex,const char* datos,const char* etiqueta){
        uint32_t seq=0;size_t n=0,l=0;uint8_t recibida[32],calculada[32];
        if(!Contrato::entero(contador,seq)||seq!=v.recibida()+1||!seq||!ivhex||strlen(ivhex)!=32||!Contrato::hex(ivhex,iv,16,l)||l!=16
            ||!datos||strlen(datos)>2592||!Contrato::hex(datos,entrada,1296,n)||!n||n%16||!etiqueta||strlen(etiqueta)!=64||!Contrato::hex(etiqueta,recibida,32,l)||l!=32)return nullptr;
        if(!firmar(v,'C',id,seq,ivhex,datos,calculada)||!CriptoCanal::iguales(recibida,calculada,32))return nullptr;
        if(!CriptoCanal::aes(false,v.aes(),iv,entrada,n,salida,sizeof salida))return nullptr;
        const unsigned p=salida[n-1];if(!p||p>16||p>n)return nullptr;for(size_t i=n-p;i<n;++i)if(salida[i]!=p)return nullptr;
        n-=p;if(!n||n>1280)return nullptr;for(size_t i=0;i<n;++i)if(salida[i]<32||salida[i]>126)return nullptr;
        if(!v.aceptarSecuencia(seq))return nullptr;
        salida[n]=0;return reinterpret_cast<char*>(salida);
    }
    bool cifrar(VinculoWifi& v,uint32_t id,const char* plano,char* destino,size_t capacidad){
        size_t n=strlen(plano);if(!n||n>1280)return false;const uint8_t p=uint8_t(16-n%16);memcpy(entrada,plano,n);memset(entrada+n,p,p);n+=p;
        CriptoCanal::azar(iv,16);if(!CriptoCanal::aes(true,v.aes(),iv,entrada,n,salida,sizeof salida))return false;
        Contrato::aHex(salida,n,hex_);char ivhex[33],tag[65];uint8_t mac[32];Contrato::aHex(iv,16,ivhex);
        if(!firmar(v,'S',id,v.recibida(),ivhex,hex_,mac))return false;
        Contrato::aHex(mac,32,tag);
        const int l=snprintf(destino,capacidad,"CIFRADO %lu %s %s %s",(unsigned long)v.recibida(),ivhex,hex_,tag);
        return l>0&&size_t(l)<capacidad;
    }
};
