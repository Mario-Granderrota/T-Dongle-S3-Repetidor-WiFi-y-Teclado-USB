#pragma once
#include <stdint.h>
// Un unico interprete de BOOT. Los consumidores reciben eventos exclusivos.
class GestosBoton final {
    bool muestra=false,estable=false,pendiente=false,segundo=false,consumido=false;
    uint32_t cambio=0,inicio=0,liberado=0;
public:
    enum class Evento:uint8_t{Nada,Simple,Doble,Largo};
    static constexpr uint32_t REBOTE=25,DOBLE=280,LARGA=900;
    Evento paso(uint32_t ahora,bool pulsado,bool consumir=false){
        if(pulsado!=muestra){muestra=pulsado;cambio=ahora;}
        if(consumir){consumido=true;pendiente=segundo=false;}
        if(consumido){
            if(!consumir&&!muestra&&uint32_t(ahora-cambio)>=REBOTE){consumido=estable=pendiente=segundo=false;}
            return Evento::Nada;
        }
        // Un segundo inicio fuera de ventana no debe tragarse el clic anterior.
        if(pendiente&&!segundo&&uint32_t(ahora-liberado)>DOBLE&&(!muestra||uint32_t(cambio-liberado)>DOBLE)){
            pendiente=false;return Evento::Simple;
        }
        if(muestra!=estable&&uint32_t(ahora-cambio)>=REBOTE){
            estable=muestra;
            if(estable){inicio=cambio;segundo=pendiente&&uint32_t(inicio-liberado)<=DOBLE;}
            else{
                const uint32_t duracion=cambio-inicio;
                if(duracion>=LARGA){pendiente=segundo=false;return Evento::Largo;}
                if(segundo){pendiente=segundo=false;return Evento::Doble;}
                pendiente=true;liberado=cambio;
            }
        }
        // Esperar al segundo flanco, incluso si su liberacion llega despues de 400 ms.
        if(pendiente&&!muestra&&!estable&&uint32_t(ahora-liberado)>DOBLE){pendiente=false;return Evento::Simple;}
        return Evento::Nada;
    }
};
