#pragma once
#include "../librerias/PerfilRed.h"
#include <Preferences.h>
#include <stddef.h>
#include <cstring>
#include <cstdio>
// Slot 0: perfil legado. Slots 1..4: alternativas ordenadas, expresamente autorizadas.
class FuentesWifi {
public:
    static constexpr unsigned MAX=5;
    struct Fuente {char ssid[33]{};char clave[64]{};uint32_t crc=0;};
private:
    Fuente datos[MAX]{};
    static uint32_t huella(const Fuente& f){uint32_t v=2166136261u;auto p=reinterpret_cast<const uint8_t*>(&f);for(size_t i=0;i<sizeof(f.ssid)+sizeof(f.clave);++i){v^=p[i];v*=16777619u;}return v;}
    static bool valida(const Fuente& f,const PerfilRed& p){
        if(!memchr(f.ssid,0,sizeof f.ssid)||!memchr(f.clave,0,sizeof f.clave))return false;
        PerfilRed q=p;strcpy(q.ssidEntrada,f.ssid);strcpy(q.claveEntrada,f.clave);return AlmacenRed::validar(q);
    }
    static void clave(unsigned i,char* s){snprintf(s,8,"red%u",i);}
public:
    void cargar(const PerfilRed& p){for(auto& f:datos)f=Fuente{};strcpy(datos[0].ssid,p.ssidEntrada);strcpy(datos[0].clave,p.claveEntrada);Preferences n;if(!n.begin("tdfuentes",true))return;
        for(unsigned i=1;i<MAX;++i){char k[8];clave(i,k);Fuente f{};if(n.getBytesLength(k)==sizeof f&&n.getBytes(k,&f,sizeof f)==sizeof f&&f.crc==huella(f)&&valida(f,p)&&!duplicada(f.ssid,i))datos[i]=f;}n.end();}
    bool duplicada(const char* s,unsigned salvo)const{for(unsigned i=0;i<MAX;++i)if(i!=salvo&&datos[i].ssid[0]&&!strcmp(s,datos[i].ssid))return true;return false;}
    bool guardar(unsigned i,const Fuente& f,const PerfilRed& p){
        if(!i||i>=MAX||!valida(f,p)||duplicada(f.ssid,i))return false;
        Fuente nuevo{};strcpy(nuevo.ssid,f.ssid);strcpy(nuevo.clave,f.clave);nuevo.crc=huella(nuevo);
        Preferences n;if(!n.begin("tdfuentes",false))return false;char k[8];clave(i,k);Fuente leido{};
        // Comparar el dato persistido validado, no solo la cache en RAM.
        bool igual=n.getBytesLength(k)==sizeof leido&&n.getBytes(k,&leido,sizeof leido)==sizeof leido
            &&leido.crc==huella(leido)&&!strcmp(leido.ssid,nuevo.ssid)&&!strcmp(leido.clave,nuevo.clave);
        bool ok=igual||(n.putBytes(k,&nuevo,sizeof nuevo)==sizeof nuevo&&n.getBytes(k,&leido,sizeof leido)==sizeof leido
            &&leido.crc==nuevo.crc&&huella(leido)==huella(nuevo)&&!memcmp(leido.ssid,nuevo.ssid,sizeof nuevo.ssid)&&!memcmp(leido.clave,nuevo.clave,sizeof nuevo.clave));
        n.end();if(ok)datos[i]=nuevo;return ok;
    }
    bool borrar(unsigned i){if(!i||i>=MAX)return false;Preferences n;if(!n.begin("tdfuentes",false))return false;char k[8];clave(i,k);bool ok=!n.isKey(k)||n.remove(k);n.end();if(ok)datos[i]=Fuente{};return ok;}
    const Fuente& ver(unsigned i)const{return datos[i<MAX?i:0];}
    bool existe(unsigned i)const{return i<MAX&&datos[i].ssid[0];}
    unsigned siguiente(unsigned i)const{for(unsigned j=1;j<=MAX;++j){unsigned k=(i+j)%MAX;if(existe(k))return k;}return 0;}
};
