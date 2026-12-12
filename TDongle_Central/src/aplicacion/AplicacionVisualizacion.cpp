#include "Aplicacion.h"
void Aplicacion::seleccionarPagina(uint8_t nueva,uint32_t ahora){
    pagina=nueva;menu.mostrar(nueva==1?MenuLocal::Vista::Estado:nueva==2?MenuLocal::Vista::Energia:MenuLocal::Vista::Inicio);lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
}
void Aplicacion::actualizarPantalla(uint32_t ahora){
    Pantalla::pasoEnergia(ahora,pantallaManual&&!parada?objetivo.brillo:0);
    if(!Pantalla::listaParaDibujar()||!Pantalla::brilloActual()){panelAnterior=false;return;}
    const bool claveGrande=menu.vista()==MenuLocal::Vista::Vincular&&vinculo.preparada();
    const unsigned vista=red.cambioEnMs(ahora)?101:teclado.pendiente()?100:claveGrande?200:unsigned(menu.vista());
    if(!panelAnterior||vista!=vistaMenuAnterior){
        panelAnterior=true;vistaMenuAnterior=vista;Pantalla::limpiarPantalla();lineas.invalidar();tramos.invalidar();contenidoDibujado=false;claveDibujada[0]=0;
        relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
        if(pantallaRemota.visible())pantallaRemota.repintar();
    }
    if(vista<100&&menu.vista()==MenuLocal::Vista::Inicio&&pantallaRemota.visible()){
        if(!contenidoDibujado){
            Pantalla::limpiarPantalla();contenidoDibujado=true;escenaDibujada=999;
            if(!pantallaRemota.belen()&&!pantallaRemota.historia())Pantalla::bandaContenido(false,pantallaRemota.salvapantallas()?"SALVAPANTALLAS":"MENSAJE / IMAGEN",ST7735_YELLOW);
            Pantalla::bandaContenido(true,"BOOT: cerrar",ST7735_YELLOW);
        }
        pantallaRemota.presentar([](unsigned y,uint16_t* p){Pantalla::regionRGB(0,uint16_t(y+10),160,1,p);});
        pantallaRemota.animar(ahora,[](unsigned x,unsigned y,uint16_t* p){Pantalla::regionRGB(uint16_t(x),uint16_t(y+10),3,3,p);});
        pantallaRemota.animarBelen(ahora,[](unsigned x,unsigned y,unsigned w,unsigned h,uint16_t* p){Pantalla::regionRGB(uint16_t(x),uint16_t(y+10),uint16_t(w),uint16_t(h),p);});
        pantallaRemota.animarHistoria(ahora,[](unsigned x,unsigned y,unsigned w,unsigned h,uint16_t* p){Pantalla::regionRGB(uint16_t(x),uint16_t(y+10),uint16_t(w),uint16_t(h),p);});
        if(pantallaRemota.historia()&&escenaDibujada!=pantallaRemota.escenaHistoria()){
            escenaDibujada=pantallaRemota.escenaHistoria();
            Pantalla::bandaContenido(false,pantallaRemota.rotuloHistoria(),ST7735_YELLOW);
        }
        if(pantallaRemota.belen()&&escenaDibujada!=pantallaRemota.escenaBelen()){
            escenaDibujada=pantallaRemota.escenaBelen();
            Pantalla::bandaContenido(false,BelenNavidad::rotulo(escenaDibujada),ST7735_YELLOW);
        }
        return;
    }
    if(contenidoDibujado){Pantalla::limpiarPantalla();contenidoDibujado=false;lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);}
    // Generar el estado textual a 10 Hz; no limitar las filas ya pendientes
    // ni el repintado de imagenes, la energia o el tratamiento de BOOT.
    if(relojPantalla.vence(ahora,true)){
        char filas[7][80]{};using V=MenuLocal::Vista;
        const auto modoTX=regulador.modoPotencia();using M=PotenciaAdaptativa::Modo;
        const char* rotuloTX=modoTX==M::Reposo?"REPOSO":modoTX==M::Busqueda?"BUSCA":"AUTO";
        auto poner=[&](unsigned f,const char* s){snprintf(filas[f],sizeof filas[f],"%s",s);};
        if(red.cambioEnMs(ahora)){
            poner(0,"CAMBIO WIFI GUARDADO");snprintf(filas[1],80,"Aplicar en %lu s",(unsigned long)((red.cambioEnMs(ahora)+999)/1000));
            poner(2,"Conecta el PC a:");snprintf(filas[3],80,"%.25s",red.actual().ssidSalida);if(strlen(red.actual().ssidSalida)>25)snprintf(filas[4],80,"%.25s",red.actual().ssidSalida+25);
            poner(5,"Luego: 2 BOOT y vincular");poner(6,"No hace falta reiniciar");
        }else if(teclado.pendiente()){
            poner(0,"TEXTO USB PREPARADO");snprintf(filas[1],80,"%u caracteres / %u s",teclado.caracteres(),teclado.segundos(ahora));
            poner(2,"Abre el documento destino");poner(3,"1 BOOT: iniciar TODO");poner(4,"2 BOOT / larga: cancelar");
            poner(5,red.encaminando()?"Repetidor: activo":"Repetidor: sin enlace");poner(6,"Teclado del receptor: ES-ES");
        }else if(menu.vista()==V::Menu||menu.vista()==V::Servicios||menu.vista()==V::Ajustes){
            poner(0,menu.vista()==V::Servicios?"SERVICIOS Y PERMISOS":menu.vista()==V::Ajustes?"AJUSTES":"MENU LOCAL / " TD_VERSION);const unsigned primera=(menu.seleccion()/4)*4;
            for(unsigned i=0;i<4&&primera+i<menu.opciones();++i){
                const unsigned opcion=primera+i;
                if(menu.vista()==V::Servicios&&opcion<2)snprintf(filas[i+1],80,"%s%s: %s",opcion==menu.seleccion()?"> ":"  ",menu.opcion(opcion),(opcion==0?hidPermitido:tftPermitida)?"SI":"NO");
                else snprintf(filas[i+1],80,"%s%s",opcion==menu.seleccion()?"> ":"  ",menu.opcion(opcion));
            }
            poner(5,"Larga: volver");poner(6,"1:siguiente 2:elegir");
        }else if(menu.vista()==V::Vincular){
            poner(0,"VINCULAR PUREBASIC");poner(1,vinculo.estado());
            if(vinculo.preparada()){poner(1,"CLAVE CONTROL / 3 MIN");poner(5,red.punto()?WiFi.softAPIP().toString().c_str():WiFi.localIP().toString().c_str());}
            else poner(2,vinculo.activa()?"Cliente autorizado":"Preparando clave...");
            snprintf(filas[3],80,"AP: %s",(red.punto()?WiFi.softAPIP().toString().c_str():"NO ACTIVO"));snprintf(filas[4],80,"LAN: %s",(red.origenDisponible()?WiFi.localIP().toString().c_str():"SIN ROUTER"));
            if(!claveGrande)poner(5,red.encaminando()?"NAT activo / clave 3 min":"Clave de control / 3 min");
            poner(6,"Doble clic: menu");
        }else if(menu.vista()==V::Acceso){
            if(menu.acceso()==0){
                poner(0,red.recuperacion()?"WIFI DE CONFIGURACION":"REDES DEL T-DONGLE");poner(1,"Origen (router):");
                RotuloRed::formar(*red.ssidOrigen()?red.ssidOrigen():red.perfil()?"Sin enlace con el router":"Sin perfil de router",ahora,filas[2],80);
                poner(3,red.recuperacion()?"WiFi basica emitida:":"WiFi repetida emitida:");RotuloRed::formar(red.ssidAP(),ahora,filas[4],80);
                poner(5,"1 clic: IP y clave WiFi");
            }else if(menu.acceso()==1){
                poner(0,"DIRECCIONES DE CONTROL");poner(1,"Desde la WiFi emitida:");
                snprintf(filas[2],80,"%s",red.punto()?WiFi.softAPIP().toString().c_str():"AP NO ACTIVO");poner(3,"Desde la red del router:");
                snprintf(filas[4],80,"%s",red.origenDisponible()?WiFi.localIP().toString().c_str():"SIN ENLACE");poner(5,"1 clic: contrasena WiFi");
            }else{
                poner(0,"CLAVE WIFI EMITIDA");poner(1,"Une texto entre corchetes");
                const size_t n=strlen(red.claveAP());
                for(unsigned f=0;f<3;++f)if(n>f*21)snprintf(filas[f+2],80,"[%.21s]",red.claveAP()+f*21);
                poner(5,"1 clic: redes actuales");
            }
            poner(6,"Doble:menu / L:atras");
        }else if(menu.vista()==V::ConfirmarRepetidor){
            poner(0,"USAR RED REPETIDA?");poner(1,"Cierra WiFi de config.");poner(2,"Conserva perfil guardado");poner(3,"Reconecta el PC al SSID");poner(4,"que aparece en la TFT");poner(5,"Doble clic: CONFIRMAR");poner(6,"Larga: cancelar");
        }else if(menu.vista()==V::ConfirmarRecuperacion){
            poner(0,"RECUPERAR WIFI BASICA?");poner(1,"Cambia el SSID activo");poner(2,"Conserva perfil guardado");poner(3,"Corta clientes de ese AP");poner(4,"Solo para reparar acceso");poner(5,"Doble clic: CONFIRMAR");poner(6,"Larga: cancelar");
        }else if(menu.vista()==V::Luz){
            poner(0,"ILUMINACION TRASERA");
            snprintf(filas[1],80,"%sEstilo: %s",menu.seleccion()==0?"> ":"  ",Iluminacion::nombreModo(perfilLuz.modo()));
            snprintf(filas[2],80,"%sLuz: %s",menu.seleccion()==1?"> ":"  ",Iluminacion::nombreNivel(perfilLuz.nivel()));
            poner(3,menu.seleccion()==2?"> Volver":"  Volver");poner(4,avisoMenu[0]?avisoMenu:"Avisos tenues y suaves");
            poner(5,"1:avanza 2:cambia");poner(6,"Larga: Ajustes");
        }else if(menu.vista()==V::Energia){
            poner(0,"ENERGIA Y BRILLO");snprintf(filas[1],80,"CPU: %u MHz",getCpuFrequencyMhz());snprintf(filas[2],80,"Chip: %d.%d C / E%u",temperatura10/10,abs(temperatura10%10),objetivo.etapa);
            snprintf(filas[3],80,"Pedido:%u%%  PWM:%u%%",Regulador::porcentajeBrillo(maxBrillo),Regulador::porcentajeBrillo(Pantalla::brilloActual()));
            poner(4,!Pantalla::pwmDisponible()?"PWM: reintentando":!tempValida?"Sensor no valido":objetivo.brillo<maxBrillo?"Limitado / 2:cambia":"Doble clic: cambia brillo");if(potenciaValida)snprintf(filas[5],80,"TX %s %d.%02d dBm",rotuloTX,int(potenciaReal)/4,(int(potenciaReal)%4)*25);else snprintf(filas[5],80,"TX %s sin lectura",rotuloTX);poner(6,"Larga: menu");
        }else if(menu.vista()==V::Estado){
            poner(0,"ESTADO DEL REPETIDOR");poner(1,red.recuperacion()?"MODO: CONFIGURACION":"MODO: RED REPETIDA");poner(2,red.encaminando()?"NAT: activo":"NAT: inactivo");
            snprintf(filas[3],80,"Router: %d dBm",red.rssi());snprintf(filas[4],80,"TCP AP:%u LAN:%u",unsigned(monitor.escuchando()),unsigned(monitorLan.escuchando()));poner(5,avisoMenu[0]?avisoMenu:red.estadoAP());poner(6,"Doble: menu");
        }else{
            snprintf(filas[0],80,"T-Dongle " TD_VERSION " / %s",rotuloTX);poner(1,"Origen (router):");
            RotuloRed::formar(*red.ssidOrigen()?red.ssidOrigen():red.perfil()?"Sin enlace con el router":"Sin perfil de router",ahora,filas[2],80);
            poner(3,red.recuperacion()?"WiFi basica emitida:":"WiFi repetida emitida:");RotuloRed::formar(red.punto()?red.ssidAP():"AP no activo",ahora,filas[4],80);
            snprintf(filas[5],80,"NAT:%s HID:%s",red.encaminando()?"SI":"NO",teclado.estado());poner(6,modoTX==M::Reposo?"1:buscar 2:vincular":"1:menu 2:vincular");
        }
        if(objetivo.etapa>=5)poner(0,"PROTECCION DE TEMPERATURA");
        if(claveGrande&&strcmp(claveDibujada,vinculo.pin())){Pantalla::tarjetaClave(vinculo.pin());strcpy(claveDibujada,vinculo.pin());}
        for(unsigned f=0;f<7;++f)if(!claveGrande||f<2||f>4)lineas.actualizar(f,filas[f],f==0||f==6?ST7735_YELLOW:ST7735_WHITE);
    }
    lineas.presentar([this](uint8_t f,const char* t,uint16_t c){tramos.presentar(f,t,c,[](uint8_t a,uint8_t b,const char* s,uint16_t color){Pantalla::tramoLinea(a,b,s,color);});});
}
