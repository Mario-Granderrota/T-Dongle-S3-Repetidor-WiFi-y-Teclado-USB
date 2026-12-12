#pragma once
#include "DibujoEscena.h"

// Una grieta negra entre llamas: sin esclerotica, contorno ocular ni marco.
// Filamentos radiales de longitud variable, brasas y rayos procedimentales.
class OjoSauron final {
    static int absI(int v){return v<0?-v:v;}
    static int limitar(int v,int a,int b){return v<a?a:v>b?b:v;}
    static unsigned ruido(unsigned x,unsigned y,unsigned f){
        uint32_t v=x*0x9e3779b9u+y*0x85ebca6bu+f*0xc2b2ae35u;
        v^=v>>16;v*=0x7feb352du;v^=v>>15;return v&255u;
    }
    static uint16_t fuego(int luz){
        using namespace DibujoEscena;
        luz=limitar(luz,0,255);
        return rgb(limitar(luz*3,0,255),limitar((luz-55)*2,0,255),limitar((luz-170)*3,0,255));
    }
    // Angulo aproximado en 256 sectores; no requiere trigonometria.
    static unsigned angulo(int x,int y){
        const int ax=absI(x),ay=absI(y);
        const unsigned a=ax>=ay?unsigned(ay*32/(ax?ax:1)):unsigned(64-ax*32/ay);
        return unsigned(y<0?(x<0?128+a:256-a):(x<0?128-a:a))&255u;
    }
    // Ruido angular interpolado: longitud de las lenguas independiente.
    static int campo(unsigned a,unsigned escala,unsigned semilla){
        const unsigned p=(a&255u)*escala, i=p>>8, t=p&255u;
        return int((ruido(i,semilla,0)*(256-t)+ruido((i+1)%escala,semilla,0)*t)>>8);
    }
    static int alturaRayo(int k,unsigned grupo){
        const unsigned tramo=unsigned(k/7),t=unsigned(k%7);
        const int a=int(ruido(tramo,grupo,19)%15)-7;
        const int b=int(ruido(tramo+1,grupo,19)%15)-7;
        return -10+k/3+(a*int(7-t)+b*int(t))/7;
    }
public:
    static constexpr char TIPO='O';
    static constexpr DibujoEscena::Zona zona(){return {4,0,152,60,250,32};}
    static unsigned escena(unsigned){return 0;}
    static const char* rotulo(unsigned){return "OJO DE SAURON";}
    static uint32_t ambiente(unsigned f){return 0xff0000u|(unsigned(35+6*DibujoEscena::onda(f))<<8);}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        if(x<4||x>=156||y<0||y>=60)return base;
        f%=32;
        const int dx=x-80,dy=y-30,ax=absI(dx),ay=absI(dy);
        // La unica silueta cerrada es la grieta vertical, negra de verdad.
        const int ancho=7-ay*ay/75;
        if(ay<24&&ancho>=0&&ax<=ancho)return 0;
        // El campo se estira horizontalmente, pero no se dibuja un perimetro.
        const int u=dx*2/3,v=dy;
        const int au=absI(u),av=absI(v);
        const int r=(au>av?au:av)+(au>av?av:au)*3/8;
        const unsigned a=angulo(u,v);
        const int n=int(ruido(unsigned(x/2),unsigned(y/2),5));
        const int ond=onda(a*3+f)+onda(a+32-f);
        const int deriva=onda(unsigned(r)+f*2)-4;
        const unsigned af=unsigned(int(a)+deriva);
        const int largo=16+campo(af,32,1)/7+ond/2;
        const int nervio=campo(af+unsigned(f/4),64,7);
        const int fibra=onda(a*7+unsigned(r*2)+32-f)*9;
        // Un nucleo incandescente y filamentos que se disuelven en negro.
        // No hay borde exterior, anillo ni elipse: cada lengua se agota sola.
        int luz=(largo-r)*5+fibra+n/11+nervio/4-60;
        luz+=limitar(23-r,0,23)*4;
        // Fuego blanco y amarillo inmediatamente junto a la grieta.
        if(ay<26&&ax<16){
            const int borde=ax-(ancho>0?ancho:0);
            luz+=limitar(8-borde,0,8)*14;
        }
        // Desvanecimiento suave en los extremos de la superficie util.
        luz-=limitar(ax-65,0,20)*9;
        luz-=limitar(ay-25,0,5)*11;
        uint16_t c=luz>5?fuego(luz):base;
        // Brasas aisladas, no un contorno de puntos alrededor del fuego.
        if(r>22&&r<50&&luz<75&&ruido(unsigned(x),unsigned(y+int(f)),3)<3&&((x+y+int(f))%5==0))c=fuego(135+n/3);
        // Descargas electricas oblicuas de dos fases, con segmentos unidos.
        // La grieta permanece negra aun durante un destello.
        if(f%8==2||f%8==3){
            const unsigned grupo=f/8;
            const int k=(grupo&1u)?dx-12:-dx-12;
            if(k>=0&&k<=59){
                const int yy=(grupo&2u)?-dy:dy;
                const int h=alturaRayo(k,grupo),prev=alturaRayo(k?k-1:0,grupo);
                const int bajo=h<prev?h:prev,alto=h>prev?h:prev;
                if(yy>=bajo&&yy<=alto)c=rgb(255,255,225);
                else if(yy>=bajo-1&&yy<=alto+1)c=rgb(255,128,48);
                else if(k>20&&k<34&&yy==h-(k-20)/2)c=rgb(255,186,96);
            }
        }
        return c;
    }
};
