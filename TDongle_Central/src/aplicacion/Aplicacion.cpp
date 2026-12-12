#include "Aplicacion.h"
void Aplicacion::cerrarVinculo(){vinculo.cerrar();teclado.cancelar();pantallaRemota.cancelar();}
void Aplicacion::perderCanal(){
    // Fallo de transporte o de canal: descartar claves de trafico en el
    // siguiente paso, cancelar trabajos y conservar solo el derecho a recuperar.
    teclado.cancelar();if(!pantallaRemota.salvapantallas())pantallaRemota.cancelar();
    if(monitorActual)monitorActual->cerrar("CANAL");
}
void Aplicacion::iniciar(){
    aplicarCPU(80,millis());perfilLuz.cargar();ControlLuz::inicializar();Pantalla::inicializar();Pantalla::pasoEnergia(millis(),32);
    pinMode(0,INPUT_PULLUP);iniciarTransporte();red.iniciar(millis());if(red.recuperacion())menu.mostrar(MenuLocal::Vista::Acceso);
}
void Aplicacion::rearmarBusqueda(uint32_t ahora){
    if(parada)return;
    regulador.rearmarPotencia(ahora);
    // Muestrear de nuevo en el siguiente paso, respetando los techos termicos.
    relojEnergia.reiniciar(ahora-1000u);
    relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
}
void Aplicacion::atenderMenu(GestosBoton::Evento e,uint32_t ahora){
    if(e==GestosBoton::Evento::Nada)return;
    if(!pantallaManual||maxBrillo<13){pantallaManual=true;maxBrillo=26;}
    avisoMenu[0]=0;const auto accion=menu.paso(e);
    using A=MenuLocal::Accion;
    switch(accion){
        case A::Vincular:rearmarBusqueda(ahora);cerrarVinculo();vinculo.abrir(ahora);break;
        case A::CerrarSesion:cerrarVinculo();break;
        case A::AlternarHID:hidPermitido=!hidPermitido;if(!hidPermitido)teclado.cancelar();break;
        case A::AlternarTFT:tftPermitida=!tftPermitida;if(!tftPermitida)pantallaRemota.cancelar();break;
        case A::Recuperar:
            cerrarVinculo();monitor.cerrar();monitorLan.cerrar();
            if(!red.recuperarAcceso()){strcpy(avisoMenu,"No se pudo abrir config.");menu.mostrar(MenuLocal::Vista::Estado);}break;
        case A::UsarRepetidor:
            if(red.usarRepetidor(ahora)){cerrarVinculo();monitor.cerrar();monitorLan.cerrar();menu.mostrar(MenuLocal::Vista::Acceso);}
            else {strcpy(avisoMenu,red.probando()?"Espera prueba de WiFi":!red.perfil()?"Guarda primero el perfil":!red.origenDisponible()?"Router no disponible":"No se pudo cambiar el AP");menu.mostrar(MenuLocal::Vista::Estado);}break;
        case A::ModoLuz:if(!perfilLuz.guardar((perfilLuz.modo()+1)%3,perfilLuz.nivel()))strcpy(avisoMenu,"No se pudo guardar LED");break;
        case A::NivelLuz:if(!perfilLuz.guardar(perfilLuz.modo(),perfilLuz.nivel()>=3?1:perfilLuz.nivel()+1))strcpy(avisoMenu,"No se pudo guardar LED");break;
        case A::Brillo:{
            static constexpr unsigned niveles[]={13,26,38,51,64,102,153,204,255};
            unsigned siguiente=niveles[0];for(unsigned n:niveles)if(n>maxBrillo){siguiente=n;break;}maxBrillo=siguiente;break;
        }
        case A::Girar:
            Pantalla::ajustarPerfil(Pantalla::perfilActual(),1-Pantalla::giroActual());
            if(!Pantalla::guardarPerfil()){Pantalla::restaurarPerfil();strcpy(avisoMenu,"No se pudo guardar giro");}
            contenidoDibujado=false;vistaMenuAnterior=999;claveDibujada[0]=0;lineas.invalidar();tramos.invalidar();break;
        default:break;
    }
    // Mantener la cache al navegar; la transicion de vista invalida lo necesario.
    relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
}
void Aplicacion::paso(){
    const uint32_t ahora=millis();actualizarRed(ahora);
    if(relojEnergia.vence(ahora,true)){
        actualizarEnergia(ahora);
        anuncio.paso(ahora,!parada&&red.punto(),red.conectado(),red.encaminando(),usbOk,uint32_t(WiFi.localIP()),uint32_t(WiFi.softAPIP()));
    }
    const bool conexion=(vinculo.propietario(1,monitor.conexion())&&monitor.sesion().vigente(ahora))
        ||(vinculo.propietario(2,monitorLan.conexion())&&monitorLan.sesion().vigente(ahora));
    const bool antes=vinculo.activa();vinculo.paso(ahora,!parada,conexion);
    if(antes&&!vinculo.activa()){teclado.cancelar();if(!vinculo.reservada()||!pantallaRemota.salvapantallas())pantallaRemota.cancelar();}
    if(parada)internet.observar(false);
    atenderTransporte(ahora);
    const bool boton=digitalRead(0)==LOW;
    const bool esperabaBoot=teclado.pendiente();
    const bool rearme=teclado.consumirInicio();
    const auto gesto=gestos.paso(ahora,boton,teclado.escribiendo()||rearme||red.cambioEnMs(ahora));
    if(!parada&&gesto!=GestosBoton::Evento::Nada){
        regulador.registrarUsoPantalla(ahora);
        // Aplicar la nueva consigna en el siguiente paso, no esperar al periodo.
        relojEnergia.reiniciar(ahora-1000u);
        relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
    }
    if(esperabaBoot){
        if(gesto==GestosBoton::Evento::Simple)teclado.confirmar(ahora);
        else if(gesto==GestosBoton::Evento::Doble||gesto==GestosBoton::Evento::Largo)teclado.cancelar();
    }else if(pantallaRemota.visible()&&!menu.abierto()&&!teclado.ocupado()&&!red.cambioEnMs(ahora)&&gesto!=GestosBoton::Evento::Nada){
        pantallaRemota.cancelar(); // No se interpreta tambien como menu/HID.
        if(!parada&&regulador.modoPotencia()==PotenciaAdaptativa::Modo::Reposo)rearmarBusqueda(ahora);
    }else if(!parada&&gesto!=GestosBoton::Evento::Nada&&!teclado.ocupado()&&!pantallaRemota.activa()&&!red.cambioEnMs(ahora)&&regulador.modoPotencia()==PotenciaAdaptativa::Modo::Reposo){
        // Un clic en Inicio despierta sin revocar el vinculo recuperable.
        // En otras vistas se conserva la navegacion; doble clic sigue vinculando.
        rearmarBusqueda(ahora);
        if(menu.abierto()||gesto!=GestosBoton::Evento::Simple)atenderMenu(gesto,ahora);
        else if(!pantallaManual||maxBrillo<13){pantallaManual=true;maxBrillo=26;}
    }else atenderMenu(gesto,ahora);
    pantallaRemota.paso(ahora,!parada&&tftPermitida&&tempValida&&objetivo.etapa<5&&pantallaManual&&Pantalla::pwmDisponible()&&Pantalla::listaParaDibujar()&&Pantalla::brilloActual()>0,boton&&!pantallaRemota.visible()&&!menu.abierto()&&!teclado.ocupado()&&!esperabaBoot,vinculo.activa(),!menu.abierto()&&!teclado.pendiente()&&!red.cambioEnMs(ahora));
    teclado.paso(ahora,boton,!parada&&hidPermitido&&tempValida&&objetivo.etapa<5,vinculo.activa());
    actualizarPantalla(ahora);actualizarLuz(ahora);delay(2);
}
