#pragma once
#include <stdint.h>
#include "PotenciaAdaptativa.h"
// Politica pura. Llamar con una muestra nueva por segundo; no cambia hardware.
class Regulador {
public:
    struct Entrada {bool valida; int temperatura10; bool cliente; bool consultaCliente; bool origen; int rssiOrigen; int rssiCliente; unsigned ruta=0; uint32_t generacion=0; bool reciente=false; bool soloAP=false;};
    struct Salida {unsigned cpu; int potencia4; unsigned brillo; unsigned etapa; bool parada; bool sensor; bool limitadoEnlace;};
private:
    unsigned etapa=0, cpuTermica=240;
    bool parada=false, inicio=false, huboCliente=false, enfriando=false, exceso=false, recuperando=false, sinSensor=false;
    PotenciaAdaptativa radio;
    bool usoPantalla=false;
    uint32_t ultimoUsoPantalla=0;
    uint32_t ultimoCliente=0, desdeFrio=0, desdeExceso=0, desdeRecuperacion=0, desdeSinSensor=0;
    static unsigned nivel(int t){return t>=650?5:t>=630?4:t>=600?3:t>=560?2:t>=520?1:0;}
public:
    PotenciaAdaptativa::Modo modoPotencia()const{return radio.modo();}
    void rearmarPotencia(uint32_t ahora){if(!parada)radio.rearmar(ahora);}
    // La interaccion local da margen para leer el menu sin afectar a CPU/TX.
    void registrarUsoPantalla(uint32_t ahora){usoPantalla=true;ultimoUsoPantalla=ahora;}
    static constexpr unsigned techoBrillo(unsigned etapa){
        constexpr unsigned techos[]={255,128,102,24,12,0};
        return techos[etapa<6?etapa:5];
    }
    static constexpr unsigned porcentajeBrillo(unsigned pwm){return (pwm*100u+127u)/255u;}
    Salida paso(uint32_t ahora, Entrada e, int maxPotencia4=80, unsigned maxBrillo=64){
        if(!inicio){inicio=true;ultimoCliente=ahora;}
        if(e.cliente){huboCliente=true;ultimoCliente=ahora;}
        // Una consulta fallida no significa desconexion. Conservar actividad previa.
        if(!e.consultaCliente&&huboCliente)ultimoCliente=ahora;
        bool activo=e.cliente||(huboCliente&&uint32_t(ahora-ultimoCliente)<15000);
        if(e.valida){
            sinSensor=false;
            if(e.temperatura10>=700)parada=true; // limite experimental de esta rama, enclavado
            unsigned deseada=nivel(e.temperatura10);
            if(deseada>etapa){etapa=deseada;enfriando=false;}
            static constexpr int umbrales[]={0,520,560,600,630,650};
            if(etapa&&e.temperatura10<=umbrales[etapa]-30){
                if(!enfriando){desdeFrio=ahora;enfriando=true;}
                else if(uint32_t(ahora-desdeFrio)>=60000){--etapa;enfriando=false;}
            }else enfriando=false;
            if(etapa==5&&e.temperatura10>=650){
                recuperando=false;
                if(!exceso){desdeExceso=ahora;exceso=true;}
                else if(uint32_t(ahora-desdeExceso)>=60000){if(cpuTermica==240)cpuTermica=160;else if(cpuTermica==160)cpuTermica=80;desdeExceso=ahora;}
            }else exceso=false;
            if(cpuTermica<240&&e.temperatura10<=550){
                if(!recuperando){desdeRecuperacion=ahora;recuperando=true;}
                else if(uint32_t(ahora-desdeRecuperacion)>=300000){cpuTermica=cpuTermica==80?160:240;recuperando=false;}
            }else recuperando=false;
        }else{
            enfriando=exceso=recuperando=false;
            if(!sinSensor){sinSensor=true;desdeSinSensor=ahora;}
            if(uint32_t(ahora-desdeSinSensor)>=30000)parada=true;
        }
        // La radio recupera cobertura de inmediato, salvo limite del usuario,
        // sensor no fiable o proteccion termica. Etapa 4: maximo 18 dBm;
        // etapa 5 conserva el techo anterior de 8,5 dBm.
        int techo=maxPotencia4;
        if(etapa>=4&&techo>72)techo=72;
        if(etapa>=5&&techo>34)techo=34;
        if(!e.valida&&techo>56)techo=56;
        const auto tx=radio.paso(ahora,{e.ruta,e.generacion,e.reciente,e.origen,e.consultaCliente,e.cliente,e.rssiOrigen,e.rssiCliente,e.soloAP},techo);
        int p=tx.potencia4;
        bool limitado=tx.protegeEnlace;
        // Un unico techo termico para todos los valores solicitados. El ajuste
        // es monotono: no cambia de politica al cruzar el 25 %.
        unsigned b=techoBrillo(etapa);
        if(usoPantalla&&uint32_t(ahora-ultimoUsoPantalla)>=120000u)usoPantalla=false;
        const bool control=e.ruta>=1&&e.ruta<=2&&e.generacion&&e.reciente;
        if(!activo&&!control&&!usoPantalla&&b>32)b=32;
        if(!e.valida&&b>32)b=32;
        if(b>maxBrillo)b=maxBrillo;
        unsigned cpu=activo&&e.valida?cpuTermica:80;
        if(parada){cpu=80;b=0;}
        return {cpu,p,b,etapa,parada,e.valida,limitado};
    }
};
