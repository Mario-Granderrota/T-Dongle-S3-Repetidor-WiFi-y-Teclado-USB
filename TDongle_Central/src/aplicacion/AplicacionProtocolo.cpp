#include "Aplicacion.h"

void Aplicacion::publicarEstado(uint32_t id,uint32_t ahora,bool wifi){
    char s[1200],ap[13]="-",origen[13]="-",ssid[65]{},ssidOrigen[65]{},colorLed[7]{};
    Contrato::aHex(reinterpret_cast<const uint8_t*>(red.ssidAP()),strlen(red.ssidAP()),ssid);
    Contrato::aHex(reinterpret_cast<const uint8_t*>(red.ssidOrigen()),strlen(red.ssidOrigen()),ssidOrigen);
    if(!ssidOrigen[0])strcpy(ssidOrigen,"-");
    snprintf(colorLed,sizeof colorLed,"%06lX",(unsigned long)(iluminacion.color()&0xFFFFFFu));
    uint8_t mac[6]{};wifi_ap_record_t info{};
    if(!parada&&red.punto()&&esp_wifi_get_mac(WIFI_IF_AP,mac)==ESP_OK)Contrato::aHex(mac,6,ap);
    if(!parada&&red.conectado()&&esp_wifi_sta_get_ap_info(&info)==ESP_OK)Contrato::aHex(info.bssid,6,origen);
    const int escritos=snprintf(s,sizeof s,"MS=%lu CPU=%u CPU_OBJ=%u CPU_OK=%u CPU_CAMBIOS=%lu TEMP10=%d TEMP_OK=%u ETAPA=%u PARADA=%u RADIO_OFF=%u WIFI=%u AP=%u NAT=%u CLIENTE=%u CLIENTE_OK=%u RSSI_ORIGEN=%d RSSI_CLIENTE=%d TX4=%d TX4_OBJ=%d TX4_USUARIO=%u TX_OK=%u TX_ERR=%ld LIMITE_ENLACE=%u BRILLO=%u BRILLO_MAX=%u PWM_OK=%u IP=%s AP_IP=%s RED=%s AP_ESTADO=%s INTERNET=%s USB_PERFIL=%s USB_OK=%u HID_ESTADO=%s HID_PULSOS=%u BSSID_AP=%s BSSID_ORIGEN=%s HID_REMOTO=%s IE_OK=%u PAGINA=%u HID_PULSOS_REMOTOS=%u TFT_REMOTA=%s TFT_BYTES=%u MENU=%u VINCULO=%s HID_PERMITIDO=%u TFT_PERMITIDA=%u CONFIG_AP=%u HID_CARACTERES=%u CAMBIO_MS=%lu AP_SSID=%s ORIGEN_SSID=%s LED_MODO=%u LED_NIVEL=%u LED_RGB=%s LED_ESTADO=%s HID_EMITIDOS=%u HID_RITMO=%u RADIO_CANAL=%u TFT_GIRO=%u NAT_CAMBIOS=%u WIFI_CORTES=%u WIFI_MOTIVO=%u MEM_LIBRE=%u MEM_MIN=%u REINICIO=%u BUFFERS=%u CONTROL_AP=%u MEM_BLOQUE=%u TCP_AP=%s TCP_LAN=%s",
        (unsigned long)ahora,getCpuFrequencyMhz(),objetivo.cpu,unsigned(cpuOk),(unsigned long)cambiosCPU,temperatura10,unsigned(tempValida),objetivo.etapa,unsigned(parada),unsigned(WiFi.getMode()==WIFI_OFF),unsigned(!parada&&red.conectado()),unsigned(!parada&&red.punto()),unsigned(!parada&&red.encaminando()),unsigned(cliente),unsigned(listaValida),parada?-127:red.rssi(),rssiCliente,potenciaValida?int(potenciaReal):-1,potenciaPedida,maxPotencia4,unsigned(potenciaValida&&errorPotencia==ESP_OK),(long)errorPotencia,unsigned(objetivo.limitadoEnlace),unsigned(Pantalla::brilloActual()),maxBrillo,unsigned(Pantalla::pwmDisponible()),
        parada?"0.0.0.0":WiFi.localIP().toString().c_str(),!parada&&red.punto()?WiFi.softAPIP().toString().c_str():"0.0.0.0",parada?"PROTECCION":red.estado(),parada?"PROTECCION":red.estadoAP(),internet.texto(!parada&&red.origenDisponible()&&!red.probando(),false,red.ipOrigen(),red.puertaOrigen()),"HID",unsigned(usbOk),teclado.estado(),teclado.pulsaciones(),ap,origen,teclado.estado(),unsigned(anuncio.listo()),unsigned(pagina),teclado.pulsaciones(),pantallaRemota.estado(),pantallaRemota.recibidos(),unsigned(menu.abierto()),vinculo.estado(),unsigned(hidPermitido),unsigned(tftPermitida),unsigned(red.recuperacion()),teclado.caracteres(),(unsigned long)red.cambioEnMs(ahora),ssid,ssidOrigen,perfilLuz.modo(),perfilLuz.nivel(),colorLed,iluminacion.estado(),teclado.completados(),teclado.intervaloActual(),red.origenDisponible()?unsigned(WiFi.channel()):0,Pantalla::giroActual(),red.transicionesNat(),red.cortes(),red.motivoUltimoCorte(),unsigned(MuestreoHardware::libre()),unsigned(MuestreoHardware::minimoLibre()),MuestreoHardware::reinicio(),unsigned(red.buffersEstaticos()),unsigned(origenActual==1),unsigned(MuestreoHardware::mayorBloque()),monitor.causa(),monitorLan.causa());
    if(escritos<=0||size_t(escritos)>=sizeof s){responder(id,false,"ESTADO_TRUNCADO",wifi);return;}
    responder(id,true,s,wifi);
}
void Aplicacion::procesarOrden(Contrato::Orden& o,uint32_t ahora,bool){
    cifrarRespuesta=false;
    auto ok=[&](const char* s){responder(o.id,true,s,true);};auto err=[&](const char* s){responder(o.id,false,s,true);};
    if(!strcmp(o.verbo,"HOLA")&&o.n==0){
        const char* nonce=vinculo.ofrecerReanudacion(ahora,origenActual,monitorActual->conexion());
        monitorActual->sesion().abrir(ahora);char s[220];
        snprintf(s,sizeof s,"PROTO=1 FW=" TD_VERSION " USB_HID=1 USB_COM=0 PAIR=%s NONCE=%s ITER=%u CONTROL_PANTALLA=1",vinculo.estado(),nonce,ContratoComun::SEG_ITERACIONES);ok(s);return;
    }
    if(!monitorActual->sesion().tocar(ahora)){err("HOLA_REQUERIDO");return;}
    if(!strcmp(o.verbo,"REANUDAR")&&o.n==2){
        char prueba[65];const char* e=vinculo.reanudar(ahora,origenActual,monitorActual->conexion(),o.args[0],o.args[1],prueba);
        if(e)err(e);else ok(prueba);return;
    }
    if(!strcmp(o.verbo,"VINCULAR")&&o.n==2){
        char prueba[65];const char* e=vinculo.autenticar(ahora,origenActual,monitorActual->conexion(),o.args[0],o.args[1],prueba);
        if(e)err(e);else{menu.inicio();lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);ok(prueba);}return;
    }
    if(strcmp(o.verbo,"CANAL")||o.n!=4||!vinculo.propietario(origenActual,monitorActual->conexion())){err("VINCULACION_REQUERIDA");return;}
    CodecCanal::Trabajo trabajo(codec);
    char* plano=codec.descifrar(vinculo,o.id,o.args[0],o.args[1],o.args[2],o.args[3]);Contrato::Orden interior;
    if(!plano||!Contrato::analizar(plano,interior)||interior.id!=o.id){perderCanal();return;}
    vinculo.actividadAutenticada(ahora);
    cifrarRespuesta=true;ejecutarOrden(interior,ahora);cifrarRespuesta=false;
}
void Aplicacion::ejecutarOrden(Contrato::Orden& o,uint32_t ahora){
    teclado.mantener(ahora); // Solo se llega aqui desde el canal propietario autenticado.
    const auto comando=ContratoComun::identificar(o.verbo,o.n);
    auto es=[&](ContratoComun::Comando v){return comando==v;};
    auto ok=[&](const char* s){responder(o.id,true,s,true);};auto err=[&](const char* s){responder(o.id,false,s,true);};
    if(es(ContratoComun::Comando::ESTADO)){publicarEstado(o.id,ahora,true);return;}
    if(es(ContratoComun::Comando::PERFIL)){
        char a[65]{},b[65]{},c[65]{},s[320];if(red.perfil())Contrato::aHex(reinterpret_cast<const uint8_t*>(red.actual().ssidEntrada),strlen(red.actual().ssidEntrada),a);
        const char* ssid=red.perfil()?red.actual().ssidSalida:red.ssidAP();Contrato::aHex(reinterpret_cast<const uint8_t*>(ssid),strlen(ssid),b);
        Contrato::aHex(reinterpret_cast<const uint8_t*>(red.ssidAP()),strlen(red.ssidAP()),c);
        snprintf(s,sizeof s,"ENTRADA=%s SALIDA=%s PERFIL=%u ACTUAL=%s CAMBIO_MS=%lu",a,b,unsigned(red.perfil()),c,(unsigned long)red.cambioEnMs(ahora));ok(s);return;
    }
    if(parada){err("PROTECCION_ENCLAVADA");return;}
    uint32_t valor=0;
    if(es(ContratoComun::Comando::ESCRIBIR_CANCELAR)){teclado.cancelar();ok("ESCRITURA_CANCELADA");return;}
    if(es(ContratoComun::Comando::ESCRIBIR_INICIO)||es(ContratoComun::Comando::ESCRIBIR_BLOQUE)||es(ContratoComun::Comando::ESCRIBIR_LISTO)){
        if(!hidPermitido||!tempValida||objetivo.etapa>=5){err("HID_BLOQUEADO");return;}
        if(red.probando()||red.cambioEnMs(ahora)){err("CAMBIO_RED_PENDIENTE");return;}
        const char* e=nullptr;
        if(es(ContratoComun::Comando::ESCRIBIR_INICIO)){
            if(!Contrato::entero(o.args[0],valor,TecladoLocal::MAX_CARACTERES)||!valor){err("TEXTO_TAMANO");return;}
            uint32_t ritmo=0;if(!Contrato::entero(o.args[1],ritmo,40)){err("HID_RITMO");return;}
            e=teclado.comenzar(ahora,unsigned(valor),unsigned(ritmo));
        }else if(es(ContratoComun::Comando::ESCRIBIR_BLOQUE)){
            if(!Contrato::entero(o.args[0],valor,TecladoLocal::MAX_CARACTERES)){err("TEXTO_POSICION");return;}
            e=teclado.agregar(ahora,unsigned(valor),o.args[1]);
        }else e=teclado.sellar(ahora);
        if(e){err(e);return;}
        if(teclado.pendiente()){pantallaManual=true;if(maxBrillo<26)maxBrillo=26;}
        char s[64];snprintf(s,sizeof s,"CARACTERES=%u HID=%s",teclado.caracteres(),teclado.estado());ok(s);return;
    }
    if(es(ContratoComun::Comando::PANTALLA_INICIO)||es(ContratoComun::Comando::PANTALLA_BLOQUE)||es(ContratoComun::Comando::PANTALLA_FIN)){
        if(!tftPermitida||!tempValida||objetivo.etapa>=5||!pantallaManual){err("TFT_BLOQUEADA");return;}
        const char* e=nullptr;
        if(es(ContratoComun::Comando::PANTALLA_INICIO)){
            if(!pantallaRemota.habilitarSesion(ahora,vinculo.accion())){err("TFT_OCUPADA");return;}
            e=pantallaRemota.iniciar(ahora,o.args[0],o.args[1],o.args[2],o.args[3]);
        }else if(es(ContratoComun::Comando::PANTALLA_BLOQUE))e=pantallaRemota.bloque(ahora,o.args[0],o.args[1],o.args[2]);
        else e=pantallaRemota.terminar(ahora,o.args[0]);
        if(e){err(e);return;}
        if(pantallaRemota.visible())contenidoDibujado=false;
        if(pantallaRemota.visible()&&menu.vista()!=MenuLocal::Vista::Vincular&&menu.vista()!=MenuLocal::Vista::ConfirmarRecuperacion&&menu.vista()!=MenuLocal::Vista::ConfirmarRepetidor)menu.inicio();
        char s[40];snprintf(s,sizeof s,"RECIBIDOS=%u",pantallaRemota.recibidos());ok(pantallaRemota.visible()?"TFT_VISIBLE":s);return;
    }
    if(es(ContratoComun::Comando::PAGINA)){
        if(!Contrato::entero(o.args[0],valor,2)){err("PAGINA_INVALIDA");return;}
        if(teclado.pendiente()||menu.vista()==MenuLocal::Vista::Menu||menu.vista()==MenuLocal::Vista::Servicios||menu.vista()==MenuLocal::Vista::Luz||menu.vista()==MenuLocal::Vista::Ajustes||menu.vista()==MenuLocal::Vista::Vincular||menu.vista()==MenuLocal::Vista::Acceso||menu.vista()==MenuLocal::Vista::ConfirmarRecuperacion||menu.vista()==MenuLocal::Vista::ConfirmarRepetidor){err("MENU_LOCAL_ACTIVO");return;}
        seleccionarPagina(uint8_t(valor),ahora);ok("VISTA_SELECCIONADA");return;
    }
    if(es(ContratoComun::Comando::LUZ)){
        uint32_t nivel=0;
        if(!Contrato::entero(o.args[0],valor,2)||!Contrato::entero(o.args[1],nivel,3)){err("LED_PARAMETROS");return;}
        if(!perfilLuz.guardar(valor,nivel)){err("LED_NO_GUARDADO");return;}ok("LED_GUARDADO");return;
    }
    if(es(ContratoComun::Comando::ORIENTACION)){
        if(!Contrato::entero(o.args[0],valor,1)){err("GIRO_INVALIDO");return;}
        if(valor!=Pantalla::giroActual()){
            Pantalla::ajustarPerfil(Pantalla::perfilActual(),unsigned(valor));
            if(!Pantalla::guardarPerfil()){Pantalla::restaurarPerfil();err("GIRO_NO_GUARDADO");return;}
            contenidoDibujado=false;vistaMenuAnterior=999;claveDibujada[0]=0;lineas.invalidar();tramos.invalidar();relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
        }
        ok("GIRO_GUARDADO");return;
    }
    if(es(ContratoComun::Comando::POTENCIA)&&Contrato::entero(o.args[0],valor,80)){
        // Solo escalones conservadores. 80 = 20 dBm, unidades de 0,25 dBm.
        if(!ContratoComun::potenciaValida(valor)){err("ESCALON_INVALIDO");return;}
        maxPotencia4=valor;ok("SOLICITADO");return;
    }
    if(es(ContratoComun::Comando::BRILLO)){
        if(!Contrato::entero(o.args[0],valor,255)){err("BRILLO_INVALIDO");return;}
        maxBrillo=valor;pantallaManual=valor!=0;
        relojEnergia.reiniciar(ahora-1000u);relojPantalla.reiniciar(ahora-PERIODO_PANTALLA);
        ok("SOLICITADO");return;
    }
    if(es(ContratoComun::Comando::INTERNET_PROBAR)){if(red.probando()||!red.origenDisponible()||!internet.iniciar(false,red.ipOrigen(),red.puertaOrigen()))err("NO_DISPONIBLE");else ok("INICIADA");return;}
    if(es(ContratoComun::Comando::CONFIG_EDITAR)){
        if(teclado.ocupado()||strcmp(pantallaRemota.estado(),"RECIBIENDO")==0||red.cambioEnMs(ahora)){err("CONFIG_OCUPADA");return;}
        PerfilRed p{};p.version=1;
        bool valido=Contrato::campo(o.args[0],p.ssidEntrada,sizeof p.ssidEntrada)&&Contrato::campo(o.args[2],p.ssidSalida,sizeof p.ssidSalida);
        if(valido&&!strcmp(o.args[1],"-")){valido=red.perfil()&&!strcmp(p.ssidEntrada,red.actual().ssidEntrada);if(valido)strcpy(p.claveEntrada,red.actual().claveEntrada);}
        else if(valido)valido=Contrato::campo(o.args[1],p.claveEntrada,sizeof p.claveEntrada);
        // Copia local de clave: nunca se devuelve la contrasena al cliente.
        if(valido&&!strcmp(o.args[3],"=")){strcpy(p.claveSalida,p.claveEntrada);}
        else if(valido&&!strcmp(o.args[3],"-")){valido=red.perfil()&&!strcmp(p.ssidSalida,red.actual().ssidSalida);if(valido)strcpy(p.claveSalida,red.actual().claveSalida);}
        else if(valido)valido=Contrato::campo(o.args[3],p.claveSalida,sizeof p.claveSalida);
        if(valido&&AlmacenRed::validar(p)&&red.sinCambios(p))ok("SIN_CAMBIOS");
        else if(valido&&red.proponer(p,ahora))ok("PENDIENTE");else err("CONFIG_INVALIDA_O_OCUPADO");
        memset(&p,0,sizeof p);return;
    }
    err("ORDEN_NO_DISPONIBLE");
}
