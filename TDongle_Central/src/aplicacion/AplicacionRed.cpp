// RED-01/08/09: STA+AP/NAT y un cliente. Una plaza WPA no equivale a emparejamiento; no implementar bucles.
#include "Aplicacion.h"

void Aplicacion::actualizarRed(uint32_t ahora){
    if(!parada&&relojRed.vence(ahora,true)){
        red.paso(ahora);
        if(red.consumirCambio()){
            teclado.cancelar();pantallaRemota.cancelar();monitor.cerrar();monitorLan.cerrar();menu.mostrar(MenuLocal::Vista::Acceso);
            lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
        }
        if(red.consumirFalloCambio()){
            strcpy(avisoMenu,"Fallo cambio; ve Ajustes");menu.mostrar(MenuLocal::Vista::Estado);
            lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
        }
        if(relojClientes.vence(ahora,true)){
            red.actualizarClientes();wifi_sta_list_t lista{};
            listaValida=red.consultarClientes(lista);cliente=listaValida&&lista.num==1;
            rssiCliente=cliente?lista.sta[0].rssi:-127;
        }
        // Una sola plaza WPA. No hay aprendizaje MAC ni escrituras por asociacion.
        // La tabla NAT depende de las interfaces. Una consulta RSSI fallida o
        // una lista de clientes momentaneamente vacia no deben borrar flujos TCP.
        red.autorizarNat(red.origenDisponible()&&!red.probando());
        internet.observar(red.origenDisponible()&&!red.probando(),false,red.ipOrigen(),red.puertaOrigen());
    }
}
