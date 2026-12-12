#pragma once
#include <stdint.h>
#include "../TransferenciaPantalla.h"
// Relato local: estrella, camino de los tres Reyes y adoracion. El fondo
// original es inmutable; se restaura por filas y solo se repinta la zona derecha.
class BelenNavidad final {
    static constexpr unsigned X=80,Y=26,ANCHO=80,ALTO=27;
    unsigned fase_=0,fila_=0; uint32_t desde_=0;
    bool estrella_=true;
    static int posicion(unsigned fase,unsigned rey){return 132+15*int(rey)-4*int(fase<12?fase:12);}
    static bool pixel(unsigned rey,bool arrodillado,int x,int y,uint16_t& c){
        static constexpr uint16_t mantos[]={0xd946,0x04bf,0x77c8};
        static constexpr uint16_t pieles[]={0xf6b1,0xc44a,0x9367};
        const int base=arrodillado?5:0; y-=base;
        if(x<0||x>=12||y<0||y>=21-base)return false;
        if(y<=2&&x>=2&&x<=8&&(y==2||x%3==2)){c=0xffc0;return true;}
        if(y>=3&&y<=7&&x>=3&&x<=7){c=(y==5&&x==3)?0x1082:pieles[rey];return true;}
        if(y>=8&&y<=13&&x>=0&&x<=3){c=y>=11?0xffc0:mantos[rey];return true;}
        if(y>=8&&y<=18-base&&x>=3&&x<=9){c=x==4?0xffe0:mantos[rey];return true;}
        if(y>=19-base&&x>=3&&x<=9&&(x<5||x>7)){c=0x4208;return true;}
        return false;
    }
public:
    void iniciar(uint32_t ahora){fase_=0;desde_=ahora;repintar();}
    void repintar(){fila_=0;estrella_=true;}
    unsigned fase()const{return fase_;}
    unsigned escena()const{return fase_<2?0:fase_<12?1:fase_<16?2:3;}
    static const char* rotulo(unsigned escena){
        static constexpr const char* textos[]={"ESTRELLA DE BELEN","LOS REYES DE CAMINO","ANTE EL PESEBRE","FELIZ NAVIDAD"};
        return textos[escena<4?escena:0];
    }
    uint32_t ambiente()const{return fase_>=12?(fase_%2?0xffa040:0xffe090):(fase_%2?0x3040af:0xffc040);}
    template<class Dibujar> void paso(uint32_t ahora,const TransferenciaPantalla& fondo,Dibujar dibujar){
        if(fila_>=ALTO&&!estrella_&&uint32_t(ahora-desde_)>=1200){fase_=(fase_+1)%19;desde_=ahora;repintar();}
        if(estrella_){uint16_t luz[9];for(auto& p:luz)p=fase_%2?0xffff:0xffa0;dibujar(74,7,3,3,luz);estrella_=false;return;}
        if(fila_>=ALTO)return;
        // Una sola fila por vuelta: 160 bytes de SPI y 320 bytes de pila.
        uint16_t fila[TransferenciaPantalla::ANCHO];
        const unsigned y=Y+fila_;
        if(fondo.fila(y,fila)){
            for(unsigned rey=0;rey<3;++rey){
                const int px=posicion(fase_,rey);const bool rodilla=fase_>=13+rey;
                const int py=30+int(rey)%2;
                for(int i=0;i<12;++i){const int x=px+i;uint16_t c;
                    if(x>=int(X)&&x<int(X+ANCHO)&&pixel(rey,rodilla,i,int(y)-py,c))fila[x]=c;}
            }
            dibujar(X,y,ANCHO,1,fila+X);
        }
        ++fila_;
    }
};
