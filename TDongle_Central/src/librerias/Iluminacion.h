#pragma once
#include <stdint.h>
// Politica pura: un unico RGB, memoria fija y como maximo 25 pasos/s.
// Modos: 0 apagado, 1 discreto estable, 2 ambiente con respiracion lenta.
class Iluminacion final {
public:
    struct Entrada {
        bool parada=false,sensor=false;unsigned etapa=0;
        bool origen=false,repetidor=false,configuracion=false,vinculando=false;
        bool pendiente=false,escribiendo=false,terminado=false,fallo=false;
        bool recibiendo=false,contenido=false,mostrandoContenido=false;uint32_t colorContenido=0;
    };
private:
    bool iniciada=false,escribia=false,veia=false,fallaba=false,aviso=false;
    uint32_t ultimo=0,desdeAviso=0,rgb_=0;bool avisoCorrecto=false;
    int32_t canales[3]{};const char* estado_="INICIO";
    static unsigned curva(unsigned x){return (x*x*(3072u-2u*x))>>20;}
    static unsigned pulso(uint32_t ahora,uint32_t periodo){
        const unsigned p=unsigned(ahora%periodo);const unsigned mitad=unsigned(periodo/2);
        return curva((p<mitad?p:unsigned(periodo)-p)*1024u/mitad);
    }
public:
    static bool valida(unsigned modo,unsigned nivel){return modo<=2&&nivel<=3;}
    static const char* nombreModo(unsigned modo){return modo==0?"Apagado":modo==1?"Discreto":"Ambiente";}
    static const char* nombreNivel(unsigned nivel){return nivel==0?"Sin luz":nivel==1?"Muy tenue":nivel==2?"Tenue":"Moderado";}
    uint32_t color()const{return rgb_;}
    const char* estado()const{return estado_;}
    bool paso(uint32_t ahora,const Entrada& e,unsigned modo,unsigned nivel){
        if(iniciada&&uint32_t(ahora-ultimo)<40)return false;
        unsigned dt=iniciada?unsigned(ahora-ultimo):40;if(dt>80)dt=80;ultimo=ahora;iniciada=true;
        if((escribia&&!e.escribiendo&&e.terminado)||(!veia&&e.contenido)){aviso=true;avisoCorrecto=true;desdeAviso=ahora;}
        if(!fallaba&&e.fallo){aviso=true;avisoCorrecto=false;desdeAviso=ahora;}
        escribia=e.escribiendo;veia=e.contenido;fallaba=e.fallo;
        const uint32_t transcurrido=uint32_t(ahora-desdeAviso);if(aviso&&transcurrido>=1200)aviso=false;
        static constexpr unsigned limites[]={0,3,7,12};unsigned limite=valida(modo,nivel)?limites[nivel]:0;
        if(e.etapa>=4&&limite>2)limite=2;else if(e.etapa>=3&&limite>4)limite=4;
        uint32_t destino=0;unsigned amplitud=1024;estado_="APAGADO";
        if(modo&&limite){
            if(e.parada||!e.sensor||e.etapa>=5){
                // Aviso minimo aislado: 80 ms cada 10 s; nunca un destello intenso.
                limite=1;destino=(ahora%10000)<80?0xFF1800:0;estado_="PROTECCION";
            }else if(e.pendiente){destino=0xFFAA28;estado_="ESPERA_BOOT";}
            else if(e.escribiendo){destino=0x9470FF;estado_="ESCRIBIENDO";}
            else if(e.recibiendo){destino=0x408CFF;estado_="RECIBIENDO";}
            else if(e.vinculando){destino=0x407CFF;estado_="VINCULANDO";}
            else if(modo==2&&e.contenido&&e.mostrandoContenido){
                destino=e.colorContenido;const unsigned r=(destino>>16)&255,g=(destino>>8)&255,b=destino&255;
                const unsigned maximo=r>g?(r>b?r:b):(g>b?g:b);
                destino=maximo>=8?((r*255/maximo)<<16)|((g*255/maximo)<<8)|(b*255/maximo):0x163028;
                estado_="AMBIENTE";
            }else if(e.repetidor){destino=0x30D0AE;estado_="REPETIDOR";}
            else if(e.origen){destino=0x308880;estado_="LISTO";}
            else {destino=0xC47824;estado_=e.configuracion?"CONFIGURACION":"SIN_ORIGEN";}
            if(!(e.parada||!e.sensor||e.etapa>=5)){
                if(modo==2&&!e.contenido&&!e.pendiente)amplitud=768+pulso(ahora,12000)/4;
                if(aviso&&!e.pendiente&&!e.escribiendo){
                    const unsigned peso=pulso(transcurrido,1200);const uint32_t acento=avisoCorrecto?0x44DC88:0xECA030;uint32_t mezclado=0;
                    for(unsigned c=0;c<3;++c){const unsigned a=(destino>>(c*8))&255,b=(acento>>(c*8))&255;mezclado|=((a*(1024-peso)+b*peso)/1024)<<(c*8);}
                    destino=mezclado;estado_=avisoCorrecto?"CONFIRMACION":"CANCELACION";
                }
            }
        }
        uint32_t nuevo=0;
        for(unsigned c=0;c<3;++c){
            const int32_t objetivo=int32_t(((destino>>(c*8))&255)*amplitud/1024)*256;
            canales[c]+=(objetivo-canales[c])*int32_t(dt)/800;
            unsigned valor=unsigned(canales[c]>0?canales[c]:0)*limite/(255u*256u);
            if(!modo||!limite){canales[c]=0;valor=0;}
            if(e.parada||!e.sensor||e.etapa>=5){canales[c]=0;valor=modo&&limite&&destino&&c==2?1:0;}
            nuevo|=valor<<(c*8);
        }
        const bool cambia=nuevo!=rgb_;rgb_=nuevo;return cambia;
    }
};
