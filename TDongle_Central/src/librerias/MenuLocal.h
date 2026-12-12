#pragma once
#include "GestosBoton.h"
// Cuatro entradas habituales. Los cambios de red quedan dentro de Ajustes.
class MenuLocal final {
public:
    enum class Vista:uint8_t{Inicio,Menu,Vincular,Acceso,Estado,Energia,Luz,Servicios,Ajustes,ConfirmarRecuperacion,ConfirmarRepetidor};
    enum class Accion:uint8_t{Nada,Vincular,AlternarHID,AlternarTFT,Recuperar,UsarRepetidor,CerrarSesion,Brillo,ModoLuz,NivelLuz,Girar};
private:
    Vista vista_=Vista::Inicio;unsigned seleccion_=0,servicio_=0,ajuste_=0,luz_=0,acceso_=0;
public:
    Vista vista()const{return vista_;}
    unsigned seleccion()const{return vista_==Vista::Luz?luz_:vista_==Vista::Servicios?servicio_:vista_==Vista::Ajustes?ajuste_:seleccion_;}
    unsigned acceso()const{return acceso_;}
    bool abierto()const{return vista_!=Vista::Inicio;}
    void mostrar(Vista v){vista_=v;if(v==Vista::Acceso)acceso_=0;}
    void inicio(){vista_=Vista::Inicio;}
    static constexpr unsigned OPCIONES=4;
    unsigned opciones()const{return vista_==Vista::Luz?3:vista_==Vista::Ajustes?7:4;}
    const char* opcion(unsigned n)const{
        static const char* principal[]={"Vincular cliente","WiFi actual / clave","Servicios y permisos","Ajustes"};
        static const char* servicios[]={"Teclado USB","Pantalla remota","Cerrar vinculacion","Volver"};
        static const char* luz[]={"Estilo","Intensidad","Volver"};
        static const char* ajustes[]={"Brillo","Luz trasera","Diagnostico","Recuperar WiFi basica","Volver a red guardada","Girar pantalla 180","Volver"};
        return n<opciones()?(vista_==Vista::Luz?luz[n]:vista_==Vista::Servicios?servicios[n]:vista_==Vista::Ajustes?ajustes[n]:principal[n]):"";
    }
    Accion paso(GestosBoton::Evento e){
        using E=GestosBoton::Evento;
        if(e==E::Nada)return Accion::Nada;
        if(e==E::Largo){
            if(vista_==Vista::Menu)vista_=Vista::Inicio;
            else if(vista_==Vista::Estado||vista_==Vista::Energia||vista_==Vista::Luz||vista_==Vista::ConfirmarRecuperacion||vista_==Vista::ConfirmarRepetidor)vista_=Vista::Ajustes;
            else vista_=Vista::Menu;
            return Accion::Nada;
        }
        if(vista_==Vista::Inicio){
            if(e==E::Doble){vista_=Vista::Vincular;return Accion::Vincular;}
            vista_=Vista::Menu;return Accion::Nada;
        }
        if(vista_==Vista::Menu||vista_==Vista::Servicios||vista_==Vista::Ajustes||vista_==Vista::Luz){
            unsigned& seleccion=vista_==Vista::Luz?luz_:vista_==Vista::Servicios?servicio_:vista_==Vista::Ajustes?ajuste_:seleccion_;
            if(e==E::Simple){seleccion=(seleccion+1)%opciones();return Accion::Nada;}
            if(vista_==Vista::Menu){
                switch(seleccion_){
                    case 0:vista_=Vista::Vincular;return Accion::Vincular;
                    case 1:vista_=Vista::Acceso;acceso_=0;break;
                    case 2:vista_=Vista::Servicios;break;
                    case 3:vista_=Vista::Ajustes;break;
                }
            }else if(vista_==Vista::Servicios){
                switch(servicio_){
                    case 0:return Accion::AlternarHID;case 1:return Accion::AlternarTFT;
                    case 2:return Accion::CerrarSesion;case 3:vista_=Vista::Menu;break;
                }
            }else if(vista_==Vista::Luz){
                if(luz_==0)return Accion::ModoLuz;
                if(luz_==1)return Accion::NivelLuz;
                vista_=Vista::Ajustes;
            }else{
                switch(ajuste_){
                    case 0:vista_=Vista::Energia;break;case 1:vista_=Vista::Luz;break;case 2:vista_=Vista::Estado;break;
                    case 3:vista_=Vista::ConfirmarRecuperacion;break;
                    case 4:vista_=Vista::ConfirmarRepetidor;break;case 5:return Accion::Girar;case 6:vista_=Vista::Menu;break;
                }
            }
        }else if(vista_==Vista::Acceso&&e==E::Simple){acceso_=(acceso_+1)%3;}
        else if(vista_==Vista::ConfirmarRecuperacion&&e==E::Doble){mostrar(Vista::Acceso);return Accion::Recuperar;}
        else if(vista_==Vista::ConfirmarRepetidor&&e==E::Doble){mostrar(Vista::Acceso);return Accion::UsarRepetidor;}
        else if(vista_==Vista::Energia&&e==E::Doble)return Accion::Brillo;
        else if(e==E::Doble){vista_=vista_==Vista::Estado?Vista::Ajustes:Vista::Menu;}
        return Accion::Nada;
    }
};
