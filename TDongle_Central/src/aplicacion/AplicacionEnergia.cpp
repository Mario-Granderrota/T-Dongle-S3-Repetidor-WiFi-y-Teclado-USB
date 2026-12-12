// ENE-01/02/03/04: 80 MHz inicial/reposo, proteccion autonoma y cambios sin reinicio.
#include "Aplicacion.h"

void Aplicacion::aplicarCPU(unsigned frecuencia,uint32_t ahora){
    const unsigned antes=getCpuFrequencyMhz();
    if(antes==frecuencia){cpuOk=true;cpuPedida=frecuencia;return;}
    cpuOk=false;
    if(!primerCpu&&cpuPedida==frecuencia&&uint32_t(ahora-tCpu)<10000)return;
    primerCpu=false;cpuPedida=frecuencia;tCpu=ahora;
    const bool bien=setCpuFrequencyMhz(frecuencia);
    const unsigned despues=getCpuFrequencyMhz();
    cpuOk=bien&&despues==frecuencia;
    if(despues!=antes)++cambiosCPU;
}
void Aplicacion::aplicarPotencia(uint32_t ahora){
    if(parada||WiFi.getMode()==WIFI_OFF){potenciaValida=false;return;}
    int8_t actual=0;
    esp_err_t leido=esp_wifi_get_max_tx_power(&actual);
    if(potenciaPedida<0){
        if(leido!=ESP_OK||actual<8||actual>84){potenciaValida=false;return;}
        limiteInicial=actual;
    }
    const int pedido=objetivo.potencia4<limiteInicial?objetivo.potencia4:limiteInicial;
    if(potenciaPedida!=pedido||errorPotencia!=ESP_OK||leido!=ESP_OK||uint32_t(ahora-tPotencia)>=30000||
       (leido==ESP_OK&&potenciaValida&&actual!=potenciaReal)){
        potenciaPedida=pedido;tPotencia=ahora;
        errorPotencia=esp_wifi_set_max_tx_power(static_cast<int8_t>(pedido));
        leido=esp_wifi_get_max_tx_power(&actual);
    }
    potenciaValida=leido==ESP_OK;
    if(potenciaValida)potenciaReal=actual;
}
void Aplicacion::detenerRadio(){
    parada=true;
    red.autorizarNat(false);red.apOn(false);WiFi.setAutoReconnect(false);
    WiFi.disconnect(false,false);WiFi.mode(WIFI_OFF);
    potenciaValida=false;cliente=false;listaValida=false;rssiCliente=-127;
    Pantalla::pasoEnergia(millis(),0);
}
void Aplicacion::actualizarEnergia(uint32_t ahora){
    tempValida=MuestreoHardware::temperatura(temperatura10);
    const uint32_t ap=monitor.conexion(), lan=monitorLan.conexion();
    const unsigned ruta=ap&&vinculo.propietario(1,ap)&&monitor.sesion().vigente(ahora)?1:
        lan&&vinculo.propietario(2,lan)&&monitorLan.sesion().vigente(ahora)?2:0;
    objetivo=regulador.paso(ahora,{tempValida,temperatura10,cliente,listaValida,!parada&&red.conectado(),red.rssi(),rssiCliente,
        ruta,ruta==1?ap:ruta==2?lan:0,vinculo.actividadReciente(ahora),!red.perfil()&&!red.probando()},maxPotencia4,maxBrillo);
    if(objetivo.parada&&!parada)detenerRadio();
    // Si apagar WiFi falla, reintentar sin reiniciar el equipo.
    if(parada&&WiFi.getMode()!=WIFI_OFF)WiFi.mode(WIFI_OFF);
    aplicarPotencia(ahora);aplicarCPU(objetivo.cpu,ahora);
}
