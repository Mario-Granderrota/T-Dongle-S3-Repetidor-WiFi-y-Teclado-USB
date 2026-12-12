#pragma once
#include <Preferences.h>
#include "../librerias/Iluminacion.h"
// Persistir solo cambios expresos, no cada paso de animacion.
class PerfilLuz final {
    struct Datos{uint32_t version=1;uint8_t modo=2,nivel=2;uint16_t reservado=0;} datos;
public:
    void cargar(){Preferences p;Datos leidos{};if(p.begin("td-luz",true)){
        const bool ok=p.getBytesLength("datos")==sizeof leidos&&p.getBytes("datos",&leidos,sizeof leidos)==sizeof leidos;p.end();
        if(ok&&leidos.version==1&&Iluminacion::valida(leidos.modo,leidos.nivel))datos=leidos;
    }}
    unsigned modo()const{return datos.modo;}unsigned nivel()const{return datos.nivel;}
    bool guardar(unsigned modo,unsigned nivel){
        if(!Iluminacion::valida(modo,nivel))return false;
        if(modo==datos.modo&&nivel==datos.nivel)return true;
        Datos nuevos{};nuevos.modo=uint8_t(modo);nuevos.nivel=uint8_t(nivel);Preferences p;
        if(!p.begin("td-luz",false))return false;
        const bool ok=p.putBytes("datos",&nuevos,sizeof nuevos)==sizeof nuevos;p.end();if(ok)datos=nuevos;return ok;
    }
};
