#include "Aplicacion.h"
void Aplicacion::actualizarLuz(uint32_t ahora){
    Iluminacion::Entrada e;
    e.parada=parada;e.sensor=tempValida;e.etapa=objetivo.etapa;
    e.origen=red.origenDisponible();e.repetidor=red.encaminando();e.configuracion=red.recuperacion();
    e.vinculando=vinculo.preparada()||!strcmp(vinculo.estado(),"PREPARANDO");
    e.pendiente=teclado.pendiente();e.escribiendo=teclado.escribiendo();
    e.terminado=!strcmp(teclado.estado(),"FIN_INFORMES");
    e.fallo=!strcmp(teclado.estado(),"CANCELADO")||!strcmp(teclado.estado(),"CADUCADO")||!strcmp(teclado.estado(),"ERROR");
    e.recibiendo=!strcmp(pantallaRemota.estado(),"RECIBIENDO");e.contenido=pantallaRemota.visible();
    e.mostrandoContenido=e.contenido&&!menu.abierto()&&!teclado.pendiente()&&!red.cambioEnMs(ahora);
    e.colorContenido=pantallaRemota.colorMedio();
    if(iluminacion.paso(ahora,e,perfilLuz.modo(),perfilLuz.nivel()))ControlLuz::mostrarColor(iluminacion.color());
}
