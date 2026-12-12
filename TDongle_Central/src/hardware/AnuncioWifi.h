#pragma once
#include <esp_wifi.h>
#include "../librerias/AnuncioTD.h"
// RED-04: propietario exclusivo del indice 0 de Beacon/Probe Response.
// No cambia canal, potencia, asociacion, NAT ni estado de autenticacion.
class AnuncioWifi final {
    uint8_t anterior[ContratoComun::IE_LONGITUD]{};
    bool publicado=false, activo=false;
    uint32_t ultimo=0, refresco=0;
    static bool instalar(wifi_vendor_ie_type_t tipo,const uint8_t* datos){
        esp_wifi_set_vendor_ie(false,tipo,WIFI_VND_IE_ID_0,nullptr);
        return esp_wifi_set_vendor_ie(true,tipo,WIFI_VND_IE_ID_0,datos)==ESP_OK;
    }
public:
    bool listo()const{return publicado;}
    void paso(uint32_t ahora,bool ap,bool origen,bool nat,bool hid,uint32_t ipLan,uint32_t ipAP){
        if(!ap){activo=publicado=false;return;}
        if(activo&&uint32_t(ahora-ultimo)<2000)return;
        ultimo=ahora;
        uint8_t datos[ContratoComun::IE_LONGITUD];AnuncioTD::construir(datos,origen,nat,hid,origen?ipLan:0,ipAP);
        // Reinstalar cada 30 s por si el controlador recreo el AP entre muestras.
        if(activo&&publicado&&!memcmp(anterior,datos,sizeof datos)&&uint32_t(ahora-refresco)<30000)return;
        activo=true;refresco=ahora;
        const bool b=instalar(WIFI_VND_IE_TYPE_BEACON,datos);
        const bool p=instalar(WIFI_VND_IE_TYPE_PROBE_RESP,datos);
        publicado=b&&p;if(publicado)memcpy(anterior,datos,sizeof datos);
    }
};
