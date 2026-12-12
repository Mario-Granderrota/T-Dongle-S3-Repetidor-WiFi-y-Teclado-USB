// RED-01/02/07/08: conservar red original y recuperacion. NAT no conserva IP de Windows al cambiar AP.
#pragma once
#include <WiFi.h>
#include <Preferences.h>
#include <atomic>
#include <esp_random.h>
#include <esp_netif.h>
#include <esp_wifi.h>
#include "../librerias/PerfilRed.h"
#include "../hardware/NatPlataforma.h"
#include "FuentesWifi.h"
// Repetidor de una plaza WiFi. El supervisor decide si se puede habilitar NAT.
class RedCentral {
    wifi_sta_list_t estacionesObservadas{};bool estacionesValidas=false;
    PerfilRed confirmado{},candidato{};
    struct DatosAP{uint32_t version=1;char ssid[33]{};char clave[64]{};} emision{};
    std::atomic<uint16_t> ultimoMotivo{0};uint16_t ultimoFalloPrueba=0;
    std::atomic<unsigned> cortesWifi{0},motivoHistorico{0};unsigned cambiosNat=0;
    const char* resultadoAP="PENDIENTE";bool pausaIntentos=false,pausaTermicaAP=false;
    bool externo=false;uint32_t ipExterna=0,mascaraExterna=0,puertaExterna=0,dnsExterna=0;
    bool dhcpAPValido=false;uint32_t dnsPublicada=0,ultimoDhcp=0;
    bool guardarAP(){Preferences p;if(!p.begin("td-ap",false))return false;bool ok=p.putBytes("datos",&emision,sizeof emision)==sizeof emision;p.end();return ok;}
    void cargarAP(){
        if(guardado){strcpy(emision.ssid,confirmado.ssidSalida);strcpy(emision.clave,confirmado.claveSalida);return;}
        Preferences p;bool valido=false;if(p.begin("td-ap",true)){valido=p.getBytesLength("datos")==sizeof emision&&p.getBytes("datos",&emision,sizeof emision)==sizeof emision;p.end();}
        if(valido&&emision.version==1&&strnlen(emision.ssid,33)>0&&strnlen(emision.ssid,33)<=32&&strnlen(emision.clave,64)>=8&&strnlen(emision.clave,64)<=63)return;
        emision=DatosAP{};strcpy(emision.ssid,"TDongle-Config");const char* alfabeto="ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789";
        for(unsigned i=0;i<16;++i)emision.clave[i]=alfabeto[esp_random()%strlen(alfabeto)];
        emision.clave[16]=0;
        if(!guardarAP())resultadoAP="ERROR_GUARDADO_AP";
    }
    bool cambiarAP(const PerfilRed& p,uint32_t ahora){
        if(strcmp(emision.ssid,p.ssidSalida)||strcmp(emision.clave,p.claveSalida)){
            if(!cerrarAP())return false;
            strcpy(emision.ssid,p.ssidSalida);strcpy(emision.clave,p.claveSalida);
            cambioRealizado=true;ultimoAP=ahora-2000u;
        }
        rescate=false;cambioPendiente=false;falloCambio=false;resultado="CONFIRMADO";return true;
    }
    FuentesWifi fuentes;unsigned indice=0;
    bool rescate=false,cambioPendiente=false,cambioRealizado=false,falloCambio=false;uint32_t cambioDesde=0;
    char nombreOrigen[33]{};
    bool guardado=false,prueba=false,ap=false,nat=false,habilitado=true,suspendidoAP=false,ipValida=false;
    uint32_t inicio=0,ultimo=0,espera=8000,ipAnterior=0,mascaraAnterior=0,puertaAnterior=0,corte=0;
    uint32_t ultimoAP=0;bool enCorte=false; const char* resultado="SIN_PERFIL";
    const IPAddress propia{192,168,73,1},mascara{255,255,255,0};
    bool solapada(uint32_t ip,uint32_t m)const{const uint32_t a=uint32_t(propia),am=uint32_t(mascara);return !m||((ip&(m&am))==(a&(m&am)));}
    bool solapada(){const uint32_t ip=externo?ipExterna:uint32_t(WiFi.localIP()),m=externo?mascaraExterna:uint32_t(WiFi.subnetMask());return solapada(ip,m);}
    bool ajustarNat(bool on){if(nat==on)return true;auto* net=esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");if(!net)return false;
        esp_err_t r=NatPlataforma::ajustar(net,on);if(r!=ESP_OK)return false;nat=on;++cambiosNat;return true;}
    IPAddress dnsOrigen()const{if(externo)return IPAddress(dnsExterna);IPAddress d=WiFi.dnsIP();if(!uint32_t(d))d=WiFi.dnsIP(1);return d;}
    bool configurarDhcpAP(IPAddress dns,uint32_t ahora){
        ultimoDhcp=ahora;dhcpAPValido=WiFi.AP.config(propia,propia,mascara,IPAddress(192,168,73,2),dns);
        if(dhcpAPValido)dnsPublicada=uint32_t(dns);
        return dhcpAPValido;
    }
    bool cerrarAP(){if(nat&&!ajustarNat(false)){resultado="ERROR_NAT";return false;}if(ap&&!WiFi.softAPdisconnect(true)){resultado="ERROR_AP";resultadoAP="ERROR_AP";return false;}ap=false;dhcpAPValido=false;dnsPublicada=0;resultadoAP="APAGADA";estacionesObservadas={};estacionesValidas=false;enCorte=false;return true;}
    bool conectar(const PerfilRed& p,uint32_t ahora){if(nat&&!ajustarNat(false))return false;
        // SSID comun experimental: apagar AP antes de asociar STA a ese nombre.
        if(ap&&!strcmp(emision.ssid,p.ssidEntrada)&&!cerrarAP())return false;
        ultimoMotivo=0;WiFi.disconnect(false,false);WiFi.mode(!ap&&!strcmp(emision.ssid,p.ssidEntrada)?WIFI_STA:WIFI_AP_STA);WiFi.setSleep(false);WiFi.begin(p.ssidEntrada,p.claveEntrada);inicio=ultimo=ahora;espera=15000;ipValida=false;return true;}
    bool abrirAP(uint32_t ahora){if(!habilitado||pausaTermicaAP||ap)return true;
        // Con SSID comun, no anunciar AP hasta comprobar la IP de STA.
        const char* origen=prueba?candidato.ssidEntrada:guardado?(fuentes.existe(indice)?fuentes.ver(indice).ssid:confirmado.ssidEntrada):"";
        if(!externo&&(!ipValida||WiFi.status()!=WL_CONNECTED)&&*origen&&!strcmp(origen,emision.ssid)){resultadoAP="ESPERA_ORIGEN";return true;}
        // Para SSID distinto se conserva la recuperacion original.
        if(!WiFi.mode(externo?WIFI_AP:WIFI_AP_STA)){resultadoAP="ERROR_MODO_WIFI";return false;}unsigned canal=WiFi.status()==WL_CONNECTED?WiFi.channel():1;
        IPAddress dns=externo?dnsOrigen():WiFi.status()==WL_CONNECTED?dnsOrigen():IPAddress(0,0,0,0);
        if(!WiFi.softAP(emision.ssid,emision.clave,canal,0,1)||!configurarDhcpAP(dns,ahora)){WiFi.softAPdisconnect(true);resultadoAP="ERROR_AP";return false;}
        ap=true;resultadoAP="EMITIENDO";return true;}
    bool conectarIndice(unsigned i,uint32_t ahora){if(!fuentes.existe(i))return false;PerfilRed p=confirmado;strcpy(p.ssidEntrada,fuentes.ver(i).ssid);strcpy(p.claveEntrada,fuentes.ver(i).clave);if(!conectar(p,ahora))return false;indice=i;return true;}
    void revertir(uint32_t ahora){ultimoFalloPrueba=ultimoMotivo.load();prueba=false;memset(&candidato,0,sizeof candidato);resultado="RESTAURADO";if(guardado)conectarIndice(indice,ahora);else{WiFi.disconnect(false,false);ipValida=false;}}
public:
    bool recuperarAcceso(){
        if(rescate)return true;
        if(!cerrarAP())return false;
        strcpy(emision.ssid,"TDongle-Config");static const char a[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
        for(unsigned i=0;i<16;++i){emision.clave[i]=a[esp_random()&31];}
        emision.clave[16]=0;
        rescate=true;cambioPendiente=false;habilitado=true;suspendidoAP=false;pausaTermicaAP=false;return true;
    }
    bool usarRepetidor(uint32_t ahora){
        if(!guardado||prueba)return false;
        if(!rescate&&!cambioPendiente&&!strcmp(emision.ssid,confirmado.ssidSalida)&&!strcmp(emision.clave,confirmado.claveSalida))return true;
        // Con nombre comun no retirar la recuperacion si el origen aun no esta disponible.
        if(!strcmp(confirmado.ssidEntrada,confirmado.ssidSalida)&&!origenDisponible())return false;
        if(!cambiarAP(confirmado,ahora))return false;
        habilitado=true;suspendidoAP=false;return true;
    }
    bool consumirCambio(){const bool r=cambioRealizado;cambioRealizado=false;return r;}
    bool consumirFalloCambio(){const bool r=falloCambio;falloCambio=false;return r;}
    uint32_t cambioEnMs(uint32_t ahora)const{
        if(!cambioPendiente)return 0;
        const uint32_t transcurrido=uint32_t(ahora-cambioDesde);return transcurrido<8000?8000-transcurrido:1;
    }
    bool recuperacion()const{return rescate;}
    IPAddress dnsEntrada()const{return dnsOrigen();}
    bool usarUSB(bool valor,uint32_t ahora){
        if(valor==externo)return true;
        if(prueba||!ajustarNat(false))return false;
        // El origen USB no necesita STA ni siquiera cuando nunca hubo una red WiFi.
        if(valor&&!WiFi.mode(WIFI_AP))return false;
        pausaTermicaAP=false;externo=valor;ipExterna=mascaraExterna=puertaExterna=dnsExterna=0;ipValida=false;
        dhcpAPValido=false;ultimoDhcp=ahora-2000u;
        if(!valor&&guardado){conectarIndice(indice,ahora);resultado="REINTENTANDO";}
        else resultado=valor?"USB_ESPERA":"SIN_PERFIL";
        return true;
    }
    bool usaUSB()const{return externo;}
    void actualizarUSB(uint32_t ip,uint32_t mask,uint32_t gw,uint32_t dns,uint32_t ahora){
        if(!externo)return;
        if(ip!=ipExterna||mask!=mascaraExterna||gw!=puertaExterna||dns!=dnsExterna){
            if(!ajustarNat(false)){cerrarAP();}
            dhcpAPValido=false;ultimoDhcp=ahora-2000u;
        }
        ipExterna=ip;mascaraExterna=mask;puertaExterna=gw;dnsExterna=dns;
        resultado=origenDisponible()?"USB_IP":"USB_ESPERA";
        if(ap&&!dhcpAPValido&&uint32_t(ahora-ultimoDhcp)>=2000)configurarDhcpAP(IPAddress(dns),ahora);
        if(ap)resultadoAP=!origenDisponible()?"ESPERA_USB":solapada()?"SUBRED_CONFLICTO":!dhcpAPValido?"ERROR_DHCP":!dns?"SIN_DNS":"EMITIENDO";
    }
    uint32_t ipOrigen()const{return externo?ipExterna:uint32_t(WiFi.localIP());}
    uint32_t puertaOrigen()const{return externo?puertaExterna:uint32_t(WiFi.gatewayIP());}
    void iniciar(uint32_t ahora){WiFi.persistent(false);WiFi.setAutoReconnect(false);
        WiFi.useStaticBuffers(TD_WIFI_BUFFERS_ESTATICOS!=0);
        WiFi.onEvent([this](arduino_event_id_t evento,arduino_event_info_t info){if(evento==ARDUINO_EVENT_WIFI_STA_DISCONNECTED&&info.wifi_sta_disconnected.reason!=WIFI_REASON_ASSOC_LEAVE){ultimoMotivo.store(info.wifi_sta_disconnected.reason);motivoHistorico.store(info.wifi_sta_disconnected.reason);++cortesWifi;}},ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
        guardado=AlmacenRed::cargar(confirmado);cargarAP();rescate=!guardado;
        const auto modo=guardado&&!strcmp(confirmado.ssidEntrada,emision.ssid)?WIFI_STA:WIFI_AP_STA;
        if(!WiFi.mode(modo)){WiFi.mode(WIFI_OFF);WiFi.useStaticBuffers(false);WiFi.mode(modo);}
        WiFi.setSleep(false);abrirAP(ahora);
        if(guardado){resultado="CONFIRMADO";fuentes.cargar(confirmado);conectarIndice(0,ahora);}}
    unsigned motivo()const{unsigned m=ultimoMotivo.load();return m?m:ultimoFalloPrueba;}
    unsigned cortes()const{return cortesWifi.load();}
    unsigned motivoUltimoCorte()const{return motivoHistorico.load();}
    unsigned transicionesNat()const{return cambiosNat;}
    bool buffersEstaticos()const{return WiFi.useStaticBuffers();}
    const char* estadoAP()const{return pausaTermicaAP?"PAUSA_TERMICA":resultadoAP;}
    const char* ssidAP()const{return emision.ssid;}
    const char* ssidOrigen()const{return ipValida?nombreOrigen:"";}
    const char* claveAP()const{return emision.clave;}
    void pausarIntentos(bool on){pausaIntentos=on;}
    bool perfil()const{return guardado;}bool probando()const{return prueba;}bool conectado()const{return ipValida;}bool punto()const{return ap;}bool encaminando()const{return nat&&origenDisponible()&&ap&&dhcpAPValido;}
    bool origenDisponible()const{return externo?(ipExterna&&mascaraExterna&&puertaExterna):ipValida;}
    unsigned fuente()const{return indice;}
    const FuentesWifi& lista()const{return fuentes;}
    bool guardarFuente(unsigned i,const FuentesWifi::Fuente& f){return guardado&&!prueba&&i!=indice&&fuentes.guardar(i,f,confirmado);}
    bool borrarFuente(unsigned i){return guardado&&!prueba&&i!=indice&&fuentes.borrar(i);}
    int rssi()const{return ipValida?WiFi.RSSI():-127;}
    void actualizarClientes(){estacionesObservadas={};estacionesValidas=ap&&esp_wifi_ap_get_sta_list(&estacionesObservadas)==ESP_OK;}
    bool consultarClientes(wifi_sta_list_t& salida)const{salida=estacionesObservadas;return !ap||estacionesValidas;}
    unsigned clientes()const{return ap&&estacionesValidas?unsigned(estacionesObservadas.num):0;}
    const char* estado()const{return resultado;}
    const PerfilRed& actual()const{return confirmado;}
    bool sinCambios(const PerfilRed& p)const{
        if(!guardado||prueba||rescate||cambioPendiente||indice!=0||!ipValida||strcmp(resultado,"CONFIRMADO")||!AlmacenRed::iguales(p,confirmado))return false;
        if(habilitado&&!suspendidoAP&&!ap)return false;
        wifi_ap_record_t info{};
        return WiFi.status()==WL_CONNECTED&&uint32_t(WiFi.localIP())&&uint32_t(WiFi.gatewayIP())
            &&esp_wifi_sta_get_ap_info(&info)==ESP_OK&&!strncmp((const char*)info.ssid,confirmado.ssidEntrada,33);
    }
    bool proponer(const PerfilRed& p,uint32_t ahora){if(externo||prueba||cambioPendiente||!AlmacenRed::validar(p))return false;if(sinCambios(p))return true;ultimoFalloPrueba=0;if(!conectar(p,ahora))return false;candidato=p;prueba=true;resultado="PROBANDO";return true;}
    bool configurarEmision(const char* ssid,const char* clave){
        if(prueba||!ssid||!clave||strlen(ssid)<1||strlen(ssid)>32||strlen(clave)<8||strlen(clave)>63)return false;
        for(const unsigned char* p=(const unsigned char*)ssid;*p;++p)if(*p<32||*p==127)return false;
        for(const unsigned char* p=(const unsigned char*)clave;*p;++p)if(*p<32||*p>126)return false;
        if(guardado&&fuentes.duplicada(ssid,FuentesWifi::MAX))return false;
        if(!strcmp(emision.ssid,ssid)&&!strcmp(emision.clave,clave))return true;
        if(!cerrarAP())return false;
        if(guardado){
            PerfilRed nuevo=confirmado;strcpy(nuevo.ssidSalida,ssid);strcpy(nuevo.claveSalida,clave);
            if(!AlmacenRed::guardar(nuevo))return false;
            confirmado=nuevo;strcpy(emision.ssid,ssid);strcpy(emision.clave,clave);
        }else{
            DatosAP anterior=emision;strcpy(emision.ssid,ssid);strcpy(emision.clave,clave);
            if(!guardarAP()){emision=anterior;return false;}
        }
        return true;
    }
    bool puedeReintentar()const{return !externo&&!prueba&&guardado;}
    bool puedeProponer()const{return !externo&&!prueba;}
    bool reintentar(uint32_t ahora){if(externo||prueba||!guardado||!conectarIndice(indice,ahora))return false;resultado="REINTENTANDO";return true;}
    void apOn(bool on){habilitado=on;if(!on)cerrarAP();}
    // Solo se suspende un AP sin clientes comprobados y sin entrada IP.
    void protegerAP(bool caliente){
        if(!caliente||!externo){pausaTermicaAP=false;return;}
        if(pausaTermicaAP||origenDisponible()||!ap||nat)return;
        wifi_sta_list_t lista{};if(esp_wifi_ap_get_sta_list(&lista)!=ESP_OK||lista.num)return;
        if(cerrarAP())pausaTermicaAP=true;
    }
    bool apEnPausaTermica()const{return pausaTermicaAP;}
    bool apDeseado()const{return habilitado;}
    bool natReservado()const{return nat;}
    bool suspenderAP(bool on){suspendidoAP=on;return !on||!nat||ajustarNat(false);}
    void autorizarNat(bool permitido){if(!ap)return;if(suspendidoAP||!habilitado||!dhcpAPValido||!origenDisponible()||solapada())permitido=false;if(!permitido){if(!ajustarNat(false))cerrarAP();}else if(origenDisponible()){if(!nat&&!ajustarNat(true))resultado="ERROR_NAT";else if(nat&&!strcmp(resultado,"ERROR_NAT"))resultado="CONFIRMADO";}}
    void paso(uint32_t ahora){if(!habilitado&&ap)cerrarAP();
        if(cambioPendiente&&uint32_t(ahora-cambioDesde)>=8000){
            const bool origenSeguro=strcmp(confirmado.ssidEntrada,confirmado.ssidSalida)||origenDisponible();
            if(!origenSeguro||!cambiarAP(confirmado,ahora)){
                cambioPendiente=false;falloCambio=true;
                if(!origenSeguro)resultadoAP="ESPERA_ORIGEN";
            }
        }
        if(habilitado&&!pausaTermicaAP&&!ap&&uint32_t(ahora-ultimoAP)>=2000){ultimoAP=ahora;abrirAP(ahora);}
        if(externo)return;
        if(pausaIntentos){if(WiFi.status()!=WL_CONNECTED||!uint32_t(WiFi.localIP())||!uint32_t(WiFi.gatewayIP())){ipValida=false;ajustarNat(false);}return;}
        if(!guardado&&!prueba){ipValida=false;return;}
        const bool antes=ipValida;
        // Una sola lectura de cada dato para este paso. No es una muestra
        // atomica del SDK ni se reutiliza para autorizar NAT en pasos futuros.
        uint32_t ip=0,m=0,g=0;
        if(WiFi.status()==WL_CONNECTED){ip=uint32_t(WiFi.localIP());m=uint32_t(WiFi.subnetMask());g=uint32_t(WiFi.gatewayIP());}
        ipValida=ip&&m&&g;
        if(prueba&&ipValida){wifi_ap_record_t info{};ipValida=uint32_t(ahora-inicio)>=1000&&esp_wifi_sta_get_ap_info(&info)==ESP_OK&&strncmp((const char*)info.ssid,candidato.ssidEntrada,33)==0;}
        nombreOrigen[0]=0;
        if(ipValida){wifi_ap_record_t info{};if(esp_wifi_sta_get_ap_info(&info)==ESP_OK){memcpy(nombreOrigen,info.ssid,32);nombreOrigen[32]=0;}}
        if(!ipValida){
            const char* origen=prueba?candidato.ssidEntrada:guardado?(fuentes.existe(indice)?fuentes.ver(indice).ssid:confirmado.ssidEntrada):"";
            if(ap&&*origen&&!strcmp(origen,emision.ssid)&&!cerrarAP())return;
            if(antes){ajustarNat(false);inicio=ahora;enCorte=true;corte=ahora;ultimo=ahora;espera=8000;if(!prueba)WiFi.reconnect();}
            if(enCorte&&uint32_t(ahora-corte)>=60000){if(!ajustarNat(false))cerrarAP();enCorte=false;}
            if(prueba&&uint32_t(ahora-inicio)>=25000){revertir(ahora);return;}
            if(!prueba&&uint32_t(ahora-inicio)>=25000&&fuentes.siguiente(indice)!=indice){if(conectarIndice(fuentes.siguiente(indice),ahora))resultado="ALTERNATIVA";return;}
            if(!prueba&&uint32_t(ahora-ultimo)>=espera){WiFi.reconnect();ultimo=ahora;espera=espera<15000?espera*2:30000;}return;}
        if(ipValida){
            if(nat&&(ip!=ipAnterior||m!=mascaraAnterior||g!=puertaAnterior)){if(!ajustarNat(false)){cerrarAP();}}
            ipAnterior=ip;mascaraAnterior=m;puertaAnterior=g;enCorte=false;espera=8000;}
        if(prueba){if(!AlmacenRed::guardar(candidato)){revertir(ahora);return;}
            confirmado=candidato;guardado=true;fuentes.cargar(confirmado);indice=0;prueba=false;memset(&candidato,0,sizeof candidato);resultado="CONFIRMADO";
            // Dar tiempo a recibir el acuse y mostrar el SSID de destino.
            cambioPendiente=rescate||strcmp(emision.ssid,confirmado.ssidSalida)||strcmp(emision.clave,confirmado.claveSalida);cambioDesde=ahora;}
        if(!strcmp(resultado,"REINTENTANDO"))resultado="CONFIRMADO";
        ultimoMotivo=0;ultimoFalloPrueba=0;
        // El DNS puede llegar mas tarde o cambiar sin cambiar la IP de STA.
        // No reiniciar DHCP cada vez que se consulta el estado. Un fallo
        // mantiene el AP visible pero retira NAT hasta recuperar DHCP.
        const IPAddress dns=dnsOrigen();
        if(ap&&((!dhcpAPValido&&uint32_t(ahora-ultimoDhcp)>=2000)||
           (dhcpAPValido&&uint32_t(dns)!=dnsPublicada)))configurarDhcpAP(dns,ahora);
        if(solapada(ip,m)&&habilitado)resultadoAP="SUBRED_CONFLICTO";
        else if(ap)resultadoAP=!dhcpAPValido?"ERROR_DHCP":!uint32_t(dns)?"SIN_DNS":"EMITIENDO";
        
    }
};
