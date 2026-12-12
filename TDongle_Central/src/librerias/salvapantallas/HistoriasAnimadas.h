#pragma once
#include <stdint.h>
#include "../TransferenciaPantalla.h"
#include "Chimenea.h"
#include "Cafetera.h"
#include "Playa.h"
#include "Familia.h"
#include "Jardin.h"
#include "CafeteraItaliana.h"
#include "OjoSauron.h"

// Instancia de animacion sin framebuffer auxiliar ni esperas. Cada escena
// define su geometria, periodo, paleta, rotulos y reglas de pixel por separado.
class HistoriasAnimadas final {
    char tipo_=0;
    unsigned fase_=0, anterior_=0, fila_=0;
    uint32_t desde_=0;
    bool forzar_=true, completa_=false;
    template<class Escena,class Dibujar> void pasoEscena(uint32_t ahora,const TransferenciaPantalla& fondo,Dibujar dibujar){
        constexpr auto z=Escena::zona();
        static_assert(z.w>0&&z.h>0&&z.x+z.w<=TransferenciaPantalla::ANCHO&&z.y+z.h<=TransferenciaPantalla::ALTO&&z.periodo>0&&z.fases>0,"Zona de animacion invalida");
        if(completa_){
            if(uint32_t(ahora-desde_)<z.periodo)return;
            anterior_=fase_;fase_=(fase_+1)%z.fases;fila_=0;forzar_=false;completa_=false;
        }
        uint16_t fila[TransferenciaPantalla::ANCHO];
        const unsigned y=z.y+fila_;
        if(!fondo.fila(y,fila))return;
        unsigned primero=z.x+z.w,ultimo=0;
        for(unsigned x=z.x;x<z.x+z.w;++x){
            const uint16_t base=fila[x],nuevo=Escena::pixel(fase_,int(x),int(y),base);
            const uint16_t previo=forzar_?base:Escena::pixel(anterior_,int(x),int(y),base);
            fila[x]=nuevo;
            if(nuevo!=previo){if(x<primero)primero=x;ultimo=x;}
        }
        if(primero<=ultimo)dibujar(primero,y,ultimo-primero+1,1,fila+primero);
        if(++fila_==z.h){completa_=true;desde_=ahora;}
    }
public:
    static bool valida(char tipo){return tipo==Chimenea::TIPO||tipo==Cafetera::TIPO||tipo==Playa::TIPO||tipo==Familia::TIPO||tipo==Jardin::TIPO||tipo==CafeteraItaliana::TIPO||tipo==OjoSauron::TIPO;}
    void iniciar(char tipo,uint32_t ahora){tipo_=valida(tipo)?tipo:0;fase_=anterior_=0;desde_=ahora;repintar();}
    void repintar(){fila_=0;forzar_=true;completa_=false;}
    bool activa()const{return tipo_!=0;}
    unsigned fase()const{return fase_;}
    unsigned escena()const{
        switch(tipo_){
        case Chimenea::TIPO:return Chimenea::escena(fase_);
        case Cafetera::TIPO:return Cafetera::escena(fase_);
        case Playa::TIPO:return Playa::escena(fase_);
        case Familia::TIPO:return Familia::escena(fase_);
        case Jardin::TIPO:return Jardin::escena(fase_);
        case CafeteraItaliana::TIPO:return CafeteraItaliana::escena(fase_);
        case OjoSauron::TIPO:return OjoSauron::escena(fase_);
        default:return 0;
        }
    }
    const char* rotulo()const{
        switch(tipo_){
        case Chimenea::TIPO:return Chimenea::rotulo(fase_);
        case Cafetera::TIPO:return Cafetera::rotulo(fase_);
        case Playa::TIPO:return Playa::rotulo(fase_);
        case Familia::TIPO:return Familia::rotulo(fase_);
        case Jardin::TIPO:return Jardin::rotulo(fase_);
        case CafeteraItaliana::TIPO:return CafeteraItaliana::rotulo(fase_);
        case OjoSauron::TIPO:return OjoSauron::rotulo(fase_);
        default:return "SALVAPANTALLAS";
        }
    }
    uint32_t ambiente()const{
        switch(tipo_){
        case Chimenea::TIPO:return Chimenea::ambiente(fase_);
        case Cafetera::TIPO:return Cafetera::ambiente(fase_);
        case Playa::TIPO:return Playa::ambiente(fase_);
        case Familia::TIPO:return Familia::ambiente(fase_);
        case Jardin::TIPO:return Jardin::ambiente(fase_);
        case CafeteraItaliana::TIPO:return CafeteraItaliana::ambiente(fase_);
        case OjoSauron::TIPO:return OjoSauron::ambiente(fase_);
        default:return 0;
        }
    }
    template<class Dibujar> void paso(uint32_t ahora,const TransferenciaPantalla& fondo,Dibujar dibujar){
        switch(tipo_){
        case Chimenea::TIPO:pasoEscena<Chimenea>(ahora,fondo,dibujar);break;
        case Cafetera::TIPO:pasoEscena<Cafetera>(ahora,fondo,dibujar);break;
        case Playa::TIPO:pasoEscena<Playa>(ahora,fondo,dibujar);break;
        case Familia::TIPO:pasoEscena<Familia>(ahora,fondo,dibujar);break;
        case Jardin::TIPO:pasoEscena<Jardin>(ahora,fondo,dibujar);break;
        case CafeteraItaliana::TIPO:pasoEscena<CafeteraItaliana>(ahora,fondo,dibujar);break;
        case OjoSauron::TIPO:pasoEscena<OjoSauron>(ahora,fondo,dibujar);break;
        default:break;
        }
    }
};
