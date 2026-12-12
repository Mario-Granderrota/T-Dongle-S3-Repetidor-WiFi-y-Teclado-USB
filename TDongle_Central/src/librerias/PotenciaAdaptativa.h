#pragma once
#include <stdint.h>
// Politica pura: techo TX compartido STA/AP. Sin cliente autenticado, la
// busqueda de cobertura tiene un plazo fijo y no se rearma por trafico ajeno.
class PotenciaAdaptativa final {
public:
    enum class Modo:uint8_t{Busqueda,Regulacion,Reposo};
    static constexpr uint32_t BUSQUEDA_BOOT_MS=180000u, BUSQUEDA_CORTE_MS=90000u, VINCULO_ESTABLE_MS=10000u;
    static constexpr int REPOSO4=44; // 11 dBm: conserva radio y NAT, no es WiFi OFF.
    struct Entrada {unsigned ruta;uint32_t generacion;bool reciente, origen, lista, cliente;int rssiOrigen,rssiCliente;bool soloAP=false;};
    struct Salida {int potencia4; bool protegeEnlace;};
private:
    Modo modo_=Modo::Busqueda;
    int nivel_=80;
    bool iniciado_=false, esperaRecuperacion_=false, fiableAnterior_=false;
    bool ventanaVigente_=false, recuperacionDisponible_=false;
    unsigned ruta_=0; uint32_t generacion_=0, estableDesde_=0, desdeBusqueda_=0, plazoBusqueda_=BUSQUEDA_BOOT_MS, desdeAutorizado_=0;
    static constexpr int niveles[]={28,34,44,56,66,72,80};
    static bool valido(int r){return r>=-110&&r<0;}
    static int suelo(int r){return r<-78?80:r<-71?72:r<-65?66:r<-58?56:r<-50?44:r<-44?34:28;}
    static int anterior(int n){for(unsigned i=1;i<sizeof niveles/sizeof niveles[0];++i)if(niveles[i]>=n)return niveles[i-1];return 28;}
    void buscar(uint32_t ahora,uint32_t plazo){
        iniciado_=true;modo_=Modo::Busqueda;desdeBusqueda_=ahora;plazoBusqueda_=plazo;
        ventanaVigente_=true;recuperacionDisponible_=false;
        nivel_=80;fiableAnterior_=false;estableDesde_=ahora;ruta_=0;generacion_=0;
    }
public:
    Modo modo()const{return modo_;}
    // Solo invocado por la aplicacion al recibir una accion fisica BOOT.
    void rearmar(uint32_t ahora){buscar(ahora,BUSQUEDA_BOOT_MS);}
    Salida paso(uint32_t ahora, Entrada e,int techo){
        if(techo<8)techo=8;
        if(techo>80)techo=80;
        if(!iniciado_)buscar(ahora,BUSQUEDA_BOOT_MS);
        if(ventanaVigente_&&uint32_t(ahora-desdeBusqueda_)>=plazoBusqueda_)ventanaVigente_=false;
        const bool autorizado=e.ruta>=1&&e.ruta<=2&&e.generacion&&e.reciente;
        const bool fiable=autorizado&&((e.origen&&valido(e.rssiOrigen))||(e.ruta==1&&e.soloAP&&!e.origen))&&e.lista
            &&(e.ruta!=1||e.cliente)&&(!e.cliente||valido(e.rssiCliente));
        if(!autorizado){
            if(modo_==Modo::Regulacion){
                if(nivel_<80)esperaRecuperacion_=true;
                if(recuperacionDisponible_)buscar(ahora,BUSQUEDA_CORTE_MS);
                else {modo_=Modo::Busqueda;nivel_=80;fiableAnterior_=false;}
            }
            if(modo_==Modo::Busqueda&&!ventanaVigente_){modo_=Modo::Reposo;nivel_=REPOSO4;}
            // No rearmar por asociacion WPA, RSSI, HOLA, ni intentos de TCP.
            return {nivel_<techo?nivel_:techo,modo_!=Modo::Reposo&&nivel_>28};
        }
        const bool desdeReposo=modo_==Modo::Reposo;
        if(modo_!=Modo::Regulacion||ruta_!=e.ruta||generacion_!=e.generacion)desdeAutorizado_=ahora;
        else if(uint32_t(ahora-desdeAutorizado_)>=VINCULO_ESTABLE_MS)recuperacionDisponible_=true;
        // Una recuperacion fugaz no concede otros 90 s a plena potencia.
        // Solo una vinculacion que vuelve a ser estable renueva ese derecho.
        if(modo_!=Modo::Regulacion||!fiable||!fiableAnterior_||ruta_!=e.ruta||generacion_!=e.generacion){
            if(modo_==Modo::Regulacion&&ruta_&&nivel_<80)esperaRecuperacion_=true;
            modo_=Modo::Regulacion;ruta_=e.ruta;generacion_=e.generacion;estableDesde_=ahora;
            // Un propietario que logra volver a baja potencia no necesita una
            // nueva busqueda al maximo. Si el enlace lo exige, se protege.
            nivel_=80;
            if(desdeReposo&&fiable){
                int r=e.origen?e.rssiOrigen:e.rssiCliente;if(e.cliente&&e.rssiCliente<r)r=e.rssiCliente;
                nivel_=suelo(r-4);if(nivel_<REPOSO4)nivel_=REPOSO4;
            }
        }else{
            int r=e.origen?e.rssiOrigen:e.rssiCliente;if(e.cliente&&e.rssiCliente<r)r=e.rssiCliente;
            const int minimo=suelo(r), prudente=suelo(r-4);
            if(minimo>nivel_){nivel_=minimo;estableDesde_=ahora;}
            else if(prudente>=nivel_){estableDesde_=ahora;}
            else if(uint32_t(ahora-estableDesde_)>=(esperaRecuperacion_?120000u:20000u)){
                nivel_=anterior(nivel_);if(nivel_<prudente)nivel_=prudente;estableDesde_=ahora;esperaRecuperacion_=false;
            }
        }
        fiableAnterior_=fiable;
        return {nivel_<techo?nivel_:techo,nivel_>28};
    }
};
