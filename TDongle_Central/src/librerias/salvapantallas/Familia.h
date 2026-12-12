#pragma once
#include "DibujoEscena.h"

class Familia final {
    static int absI(int v){return v<0?-v:v;}
    // Las figuras comparten geometria, paleta y poses. La hermana pequena
    // escala la silueta vertical, sin duplicar recursos ni reservar memoria.
    static uint16_t nina(int x,int y,int centro,int pie,bool mayor,unsigned f,uint16_t base){
        using namespace DibujoEscena;
        const int alto=mayor?29:24;
        if(x<centro-8||x>centro+8||y<pie-alto||y>pie+1)return base;
        const int u=x-centro,v=(y-(pie-alto))*29/alto;
        const int a=absI(u),pose=int(f%4),lado=pose<2?1:-1;
        const auto pelo=rgb(100,58,34),piel=rgb(249,202,158),sombra=rgb(215,151,110);
        const auto ropa=mayor?rgb(118,101,197):rgb(241,179,73);
        const auto borde=mayor?rgb(83,68,153):rgb(190,123,43);
        uint16_t c=base;
        // Melena, cara ovalada, cuello estrecho y sonrisa.
        if(elipse(u,v,0,6,5,6)||rect(u,v,-5,5,2,8)||rect(u,v,4,5,2,8))c=pelo;
        if(elipse(u,v,0,5,4,5))c=piel;
        if(v<=2&&a<=4)c=pelo;
        if(v>=3&&v<=8&&a==4)c=pelo;
        // La escala 29/24 salta v=5 en la hermana pequena.
        const int filaOjos=mayor?5:6;
        if(v==filaOjos&&(u==-2||u==2))c=rgb(48,34,32);
        if(v==8&&a<=1)c=rgb(170,78,67);
        if(v>=9&&v<=11&&a<=1)c=piel;
        // Hombros suaves, cintura y falda; brazos alzados al jugar.
        if(v>=11&&v<=18&&a<=(v==11?2:v==12?3:v<=16?2:3))c=ropa;
        if(v>=19&&v<=22&&a<=3+(v-19)/2)c=(a==3+(v-19)/2)?borde:ropa;
        if(v==18&&a<=3)c=borde;
        if(v>=11&&v<=17){
            const int brazo=3+(v-11)/2;
            if(u==-brazo)c=piel;
            if(pose==0||pose==3){if(u==brazo)c=piel;}
            else if(u==3+(17-v)/2)c=piel;
        }
        if((pose==1||pose==2)&&v>=8&&v<=12&&u==7-(v-8)/2)c=piel;
        if(v>=23&&v<29){
            const int paso=(pose==1||pose==3)?(v-23)/3:0;
            if(u==-2-lado*paso||u==-1-lado*paso||u==2+lado*paso||u==1+lado*paso)c=(v==23?sombra:piel);
        }
        if(v>=29&&((u>=-4-lado&&u<=-1-lado)||(u>=1+lado&&u<=4+lado)))c=rgb(56,44,55);
        return c;
    }
    static uint16_t gato(int x,int y,int centro,int pie,bool izquierda,unsigned f,uint16_t base){
        using namespace DibujoEscena;
        const int u=izquierda?x-centro:centro-x,dy=y-pie;
        if(absI(u)>15||dy<-12||dy>6)return base;
        uint16_t c=base;
        const int cola=int(f%4)/2;
        if((elipse(u,dy,8,-4-cola,4,6)&&u>=7&&dy<=-2)||rect(u,dy,7,-4,5,3))c=rgb(231,130,38);
        if(elipse(u,dy,1,0,9,5))c=rgb(235,143,45);
        if(elipse(u,dy,-7,-3,5,5)||rect(u,dy,-11,-9,3,5)||rect(u,dy,-5,-9,3,5))c=rgb(246,164,58);
        if(rect(u,dy,-10,-7,1,2)||rect(u,dy,-4,-7,1,2))c=rgb(255,199,154);
        if(elipse(u,dy,-8,0,3,2))c=rgb(255,226,173);
        if((u==-9||u==-5)&&dy==-4)c=rgb(45,50,37);
        if((u==0||u==4)&&dy>=-4&&dy<=-1)c=rgb(169,79,24);
        if((u==-4||u==5)&&dy>=3&&dy<=6)c=rgb(220,119,30);
        return c;
    }
public:
    static constexpr char TIPO='F';
    static constexpr DibujoEscena::Zona zona(){return {80,15,80,45,300,48};}
    static unsigned escena(unsigned f){return f<10?0:f<30?1:f<38?2:3;}
    static const char* rotulo(unsigned f){return escena(f)==0?"EL GATO SE ACERCA":escena(f)==1?"JUGANDO CON EL GATO":escena(f)==2?"RONRONEOS EN FAMILIA":"HASTA PRONTO, GATO";}
    static uint32_t ambiente(unsigned f){return (escena(f)==1||escena(f)==2)?0xff9a70:0x80a56a;}
    static uint16_t pixel(unsigned f,int x,int y,uint16_t base){
        using namespace DibujoEscena;
        f%=48;
        const bool juego=f>=10&&f<30;
        const int paso=juego?int((f-10)%10):0;
        const int ondaJuego=paso<=5?paso:10-paso;
        const int saltoMayor=juego?(f<20?ondaJuego:ondaJuego/2):0;
        const int saltoPequena=juego?(f>=20?ondaJuego:ondaJuego/2):0;
        const int mayor=92+ondaJuego/2,pequena=113+ondaJuego/2;
        uint16_t c=nina(x,y,mayor,49-saltoMayor,true,juego?f:0,base);
        c=nina(x,y,pequena,49-saltoPequena,false,juego?f+2:0,c);
        // Dos idas y vueltas, pausa carinosa y retirada, sin saltos de posicion.
        const int centro=f<10?144-int(f)*4:juego?108+ondaJuego*3:f<38?108:108+int(f-38)*4;
        c=gato(x,y,centro,52-(juego?ondaJuego/3:0),f<10||(juego&&paso>=5)|| (f>=30&&f<38),f,c);
        if(f>=30&&f<38){
            const int h=34-int((f-30)%6)/2;
            if(elipse(x,y,104,h,2,2)||elipse(x,y,108,h,2,2)||(y>=h&&y<=h+4&&x>=106-(h+4-y)&&x<=106+(h+4-y)))c=rgb(255,94,119);
        }
        return c;
    }
};
