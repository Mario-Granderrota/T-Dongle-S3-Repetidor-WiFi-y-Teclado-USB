Procedure Transporte_Cerrar(*obj.AplicacionEstado,conservar.b=#False)
  Puerto_AnularIntento(@*obj\intento)
  *obj\ordenPendiente="" : *obj\argumentosPendientes=""
  *obj\brilloFase=0 : *obj\brilloEditado=0 : *obj\ultimoBrillo=""
  SetGadgetState(#Brillo,-1)
  If Not conservar : *obj\peticionManualHasta=0 : *obj\cambioRutaIntentado=0 : Seguro_Cerrar(@*obj\reserva) : *obj\reconectando=0 : *obj\reanudarHasta=0 : *obj\intentosConexion=0 : EndIf
  *obj\conectarBuscando=0 : Busqueda_Cerrar(@*obj\busqueda)
  ClearStructure(@*obj\plan,PlanRutas) : *obj\ipLocalSesion="" : *obj\rutaObservada="" : *obj\desdeRutaAP=0
  Sesion_Cerrar(@*obj\sesion) : Contenido_Cancelar(@*obj\contenido) : *obj\codigoPendiente="" : *obj\colaTexto="" : *obj\textoFase=0 : *obj\textoCancelar=0 : *obj\cambioRedEsperado=0 : *obj\ultimaMuestra=0 : *obj\luzLeida=0 : *obj\edicion=0
  SetGadgetText(#ClaveEntrada,"") : SetGadgetText(#ClaveSalida,"") : SetGadgetText(#ClaveVinculo,"") : Visualizacion_ActualizarControles(*obj)
EndProcedure
Procedure Transporte_Recuperar(*obj.AplicacionEstado,motivo.s)
  Protected permitido.b=Bool(GetGadgetState(#AutoReconectar)=1 And *obj\reserva\vinculada)
  If permitido And Not *obj\reconectando
    *obj\reanudarHasta=ElapsedMilliseconds()+900000 : *obj\intentosConexion=0
  EndIf
  Transporte_Cerrar(*obj,permitido)
  If permitido
    *obj\reconectando=1 : *obj\siguienteIntento=ElapsedMilliseconds()+1000
    Visualizacion_Avisar(*obj,motivo+" Se intentará recuperar el control durante quince minutos. Los envíos se cancelan y no se repiten.")
  Else
    Visualizacion_Avisar(*obj,motivo+" Genera otra clave con BOOT para vincular. No necesitas volver a configurar el WiFi.")
  EndIf
EndProcedure
Procedure Transporte_ConservarClave(*obj.AplicacionEstado)
  Seguro_Cerrar(@*obj\reserva)
  If GetGadgetState(#AutoReconectar)=1 : *obj\reserva\mac=*obj\sesion\seguro\recuperacion : *obj\reserva\vinculada=1 : EndIf
  *obj\reconectando=0 : *obj\reanudarHasta=0 : *obj\intentosConexion=0
EndProcedure
Procedure.b Transporte_Enviar(*obj.AplicacionEstado,verbo.s,args.s="")
  If *obj\sesion\pendiente And *obj\sesion\seguro\vinculada And FindString("|ORIENTACION|LUZ|BRILLO|POTENCIA|PAGINA|INTERNET_PROBAR|CONFIG_EDITAR|PERFIL|","|"+verbo+"|")
    If *obj\ordenPendiente<>"" : ProcedureReturn #False : EndIf
    *obj\ordenPendiente=verbo : *obj\argumentosPendientes=args : ProcedureReturn #True
  EndIf
  Protected e=Sesion_Enviar(@*obj\sesion,verbo,args,ElapsedMilliseconds())
  If e=#Sesion_ErrorEscritura : Transporte_Recuperar(*obj,"No se ha podido completar el envío TCP.") : EndIf
  If e=#Sesion_CanalInvalido : Transporte_Recuperar(*obj,"No se pudo proteger la orden. Canal descartado; no se repite.") : EndIf
  ProcedureReturn Bool(e=#Sesion_Enviada)
EndProcedure
Procedure Transporte_Atender(*obj.AplicacionEstado)
  Protected estabaVinculada.b=*obj\sesion\seguro\vinculada,habiaSaludo.b=*obj\sesion\listo
  Protected e=Sesion_Atender(@*obj\sesion,ElapsedMilliseconds()),verbo.s,cuerpo.s,pin.s
  If e=#Sesion_Caducada Or e=#Sesion_Desconectada Or e=#Sesion_ErrorEscritura Or e=#Sesion_CanalInvalido
    If *obj\cambioRedEsperado
      Transporte_Recuperar(*obj,"La configuración cambió el WiFi. Conecta el PC a una red local accesible; el perfil ya está guardado.")
    ElseIf e=#Sesion_CanalInvalido
      Transporte_Recuperar(*obj,"Respuesta criptográfica no válida; canal descartado.")
    ElseIf Not estabaVinculada And Not *obj\reconectando
      pin=GetGadgetText(#ClaveVinculo)
      Transporte_Cerrar(*obj)
      ; No obligar a reescribir una clave que el usuario estaba introduciendo.
      If pin<>"" : SetGadgetText(#ClaveVinculo,pin) : EndIf
      If Not habiaSaludo
        Visualizacion_Avisar(*obj,"TCP abrió, pero no se recibió HOLA válido del T-Dongle. Comprueba el diagnóstico VPN; no hace falta otra clave todavía.")
      Else
        Visualizacion_Avisar(*obj,"Conexión de espera cerrada. Pulsa Conectar de nuevo; si la clave sigue visible, puedes utilizarla.")
      EndIf
    Else
      If e=#Sesion_Caducada : Transporte_Recuperar(*obj,"Respuesta TCP caducada (10 s).") : Else : Transporte_Recuperar(*obj,"Se ha interrumpido la conexión de control.") : EndIf
    EndIf
    ProcedureReturn
  EndIf
  If e<>#Sesion_Respuesta : ProcedureReturn : EndIf
  verbo=*obj\sesion\verboRecibido : cuerpo=*obj\sesion\respuesta\cuerpo
  If Not *obj\sesion\respuesta\correcta
    If verbo="REANUDAR" : Transporte_Recuperar(*obj,"Recuperación aún no confirmada ("+cuerpo+").") : ProcedureReturn : EndIf
    If Left(verbo,9)="ESCRIBIR_"
      Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"El dispositivo rechazó "+verbo+": "+cuerpo+". Se cancela el trabajo; no se repite.") : ProcedureReturn
    EndIf
    If Left(verbo,9)="PANTALLA_" : Contenido_Cancelar(@*obj\contenido) : EndIf
    If verbo="CONFIG_EDITAR" : *obj\edicion=0 : EndIf
    If verbo="BRILLO" : *obj\brilloFase=0 : *obj\brilloEditado=0 : *obj\sesion\siguiente=0 : EndIf
    Visualizacion_Avisar(*obj,"El dispositivo rechazó "+verbo+": "+cuerpo) : ProcedureReturn
  EndIf
  Select verbo
    Case "HOLA"
      If TD1_Campo(cuerpo,"FW")<>#TD_VERSION
        Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"TCP funciona, pero el firmware es "+TD1_Campo(cuerpo,"FW")+". Utiliza firmware y cliente de la misma versión.") : ProcedureReturn
      EndIf
      If Not *obj\sesion\listo : Estado_Registrar(*obj,"HOLA TD1 válido: firmware "+#TD_VERSION+"; red de control accesible. Falta autenticar.") : EndIf
      *obj\sesion\listo=1
      Select TD1_Campo(cuerpo,"PAIR")
        Case "PREPARANDO" : Visualizacion_Avisar(*obj,"El T-Dongle prepara la vinculación sin detener el repetidor. Espera a que aparezca la clave.")
        Case "REANUDABLE"
          If *obj\reserva\vinculada And Seguro_PrepararReanudacion(@*obj\sesion\seguro,@*obj\reserva,TD1_Campo(cuerpo,"NONCE"))
            Transporte_Enviar(*obj,"REANUDAR",Seguro_PruebaReanudacion(@*obj\sesion\seguro))
          Else
            Visualizacion_Avisar(*obj,"El vínculo anterior está reservado. Para autorizar otro cliente, genera una clave nueva con BOOT.")
          EndIf
        Case "CODIGO"
          If *obj\codigoPendiente<>""
            pin=*obj\codigoPendiente : *obj\codigoPendiente=""
            If Seguro_Preparar(@*obj\sesion\seguro,pin,TD1_Campo(cuerpo,"NONCE"))
              SetGadgetText(#ClaveVinculo,"") : Transporte_Enviar(*obj,"VINCULAR",Seguro_Prueba(@*obj\sesion\seguro))
            Else : Visualizacion_Avisar(*obj,"No se pudo preparar la clave. Comprueba los diez caracteres de la TFT.") : EndIf
            pin=""
          Else : Visualizacion_Avisar(*obj,"Introduce la clave corta de la TFT y pulsa Conectar / vincular.") : EndIf
        Default
          If *obj\reconectando
            If TD1_Campo(cuerpo,"PAIR")="CERRADO"
              Visualizacion_Texto(#AvisoGlobal,"El dispositivo informa que no conserva el vínculo. BOOT permite vincular de nuevo; se mantienen los reintentos.")
            Else
              Visualizacion_Texto(#AvisoGlobal,"Esperando a que se libere la conexión anterior para recuperar el radar.")
            EndIf
            ; HOLA no esta autenticado: no destruir la reserva por una respuesta de descubrimiento.
            Transporte_Cerrar(*obj,#True) : *obj\siguienteIntento=ElapsedMilliseconds()+3000
          Else
            Visualizacion_Avisar(*obj,"TCP conectado. Doble clic BOOT en Inicio: clave de control.")
          EndIf
      EndSelect
    Case "REANUDAR"
      If Not Seguro_AceptarReanudacion(@*obj\sesion\seguro,cuerpo) : Transporte_Recuperar(*obj,"Prueba de recuperación no válida; se buscará otra conexión.") : ProcedureReturn : EndIf
      Transporte_ConservarClave(*obj) : *obj\sesion\perfilLeido=0 : *obj\sesion\siguiente=0
      Visualizacion_Avisar(*obj,"Control recuperado con claves nuevas. Los envíos anteriores están cancelados; no se repiten.")
    Case "VINCULAR"
      If Not Seguro_Aceptar(@*obj\sesion\seguro,cuerpo) : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"La respuesta de vinculación no es válida.") : ProcedureReturn : EndIf
      Transporte_ConservarClave(*obj) : *obj\sesion\perfilLeido=0 : *obj\sesion\siguiente=0 : Visualizacion_Avisar(*obj,"Cliente vinculado. Control disponible por AP o red local del router; el repetidor continúa activo.")
    Case "PERFIL"
      *obj\entradaGuardada=TD1_DesdeHex(TD1_Campo(cuerpo,"ENTRADA")) : *obj\salidaGuardada=TD1_DesdeHex(TD1_Campo(cuerpo,"SALIDA")) : *obj\perfilExiste=Bool(TD1_Campo(cuerpo,"PERFIL")="1") : *obj\sesion\perfilLeido=1
      SetGadgetText(#Entrada,*obj\entradaGuardada) : SetGadgetText(#Salida,*obj\salidaGuardada) : SetGadgetText(#PerfilInfo,"Guardado: "+*obj\entradaGuardada+" → "+*obj\salidaGuardada+" · WiFi actual: "+TD1_DesdeHex(TD1_Campo(cuerpo,"ACTUAL")))
      If Not *obj\perfilExiste : SetGadgetText(#Salida,"") : SetGadgetText(#PerfilInfo,"Sin perfil. Indica el router y su clave; la salida vacía crea Nombre-TD y reutiliza esa clave.") : EndIf
      If *obj\edicion=3
        *obj\edicion=0
        If Val(TD1_Campo(cuerpo,"CAMBIO_MS"))>0
          *obj\cambioRedEsperado=1 : Visualizacion_Avisar(*obj,"Perfil comprobado. La WiFi cambiará automáticamente a "+*obj\salidaGuardada+" tras el aviso de ocho segundos; el control intentará recuperarse automáticamente.")
        Else
          Visualizacion_Avisar(*obj,"Perfil guardado y releído. WiFi actual: "+TD1_DesdeHex(TD1_Campo(cuerpo,"ACTUAL"))+". Continúa por esta conexión.")
        EndIf
      EndIf
    Case "ESTADO"
      If Not TD1_IndexarEstado(cuerpo,@*obj\indiceEstado) : TD1_IndexarEstado(*obj\ultimoEstado,@*obj\indiceEstado) : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Estado incompleto. Control cerrado.") : ProcedureReturn : EndIf
      If *obj\brilloFase=2
        *obj\brilloFase=0 : *obj\brilloEditado=0
        If Val(TD1_ValorEstado(@*obj\indiceEstado,"BRILLO_MAX"))=*obj\brilloPedido
          Protected porcentaje.i=Visualizacion_PorcentajeBrillo(*obj\brilloPedido),efectivo.i=Visualizacion_PorcentajeBrillo(Val(TD1_ValorEstado(@*obj\indiceEstado,"BRILLO")))
          Visualizacion_Avisar(*obj,"Consigna TFT confirmada: pedido "+Str(porcentaje)+" % · PWM "+Str(efectivo)+" % · etapa "+TD1_ValorEstado(@*obj\indiceEstado,"ETAPA")+".")
        Else
          Visualizacion_Avisar(*obj,"La relectura no coincide con el brillo pedido; se muestra la consigna vigente. No se repite la orden.")
        EndIf
      EndIf
      Visualizacion_PublicarEstado(*obj,cuerpo)
      If Puerto_DireccionValida(TD1_ValorEstado(@*obj\indiceEstado,"IP")) : *obj\ipLAN=TD1_ValorEstado(@*obj\indiceEstado,"IP") : EndIf
      If Puerto_DireccionValida(TD1_ValorEstado(@*obj\indiceEstado,"AP_IP")) : *obj\ipAP=TD1_ValorEstado(@*obj\indiceEstado,"AP_IP") : EndIf
      If Val(TD1_ValorEstado(@*obj\indiceEstado,"CAMBIO_MS"))>0 And Not *obj\cambioRedEsperado
        *obj\cambioRedEsperado=1 : Visualizacion_Avisar(*obj,"Perfil guardado. En unos segundos cambiará la WiFi a "+*obj\salidaPedida+"; después reconecta el PC si es necesario; el control intentará recuperarse.")
      EndIf
      If *obj\textoFase=4
        Select TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")
          Case "FIN_INFORMES"
            *obj\textoFase=0 : *obj\colaTexto="" : Visualizacion_Avisar(*obj,"Informes USB emitidos. Verifica el texto en el receptor.")
          Case "CANCELADO","CADUCADO","ERROR","ERROR_USB","ESPERA_USB"
            *obj\colaTexto="" : *obj\textoFase=0 : Visualizacion_Avisar(*obj,"Escritura cancelada, caducada o USB no disponible. El texto no se repite.")
        EndSelect
      EndIf
      If *obj\edicion=2
        Select Configuracion_Resultado(cuerpo)
          Case 1 : *obj\edicion=3 : *obj\sesion\perfilLeido=0
          Case -1 : *obj\edicion=0 : *obj\sesion\perfilLeido=0 : Visualizacion_Avisar(*obj,"No se consolidó el cambio; se releerá el perfil restaurado.")
        EndSelect
      EndIf
    Case "ESCRIBIR_INICIO"
      If TD1_Campo(cuerpo,"CARACTERES")<>"0" Or TD1_Campo(cuerpo,"HID")<>"RECIBIENDO" : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Acuse de inicio USB incoherente.") : ProcedureReturn : EndIf
      *obj\textoFase=2
    Case "ESCRIBIR_BLOQUE"
      If Val(TD1_Campo(cuerpo,"CARACTERES"))<>*obj\textoPos+*obj\textoEnviado Or TD1_Campo(cuerpo,"HID")<>"RECIBIENDO" : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Acuse de texto incoherente; trabajo cancelado.") : ProcedureReturn : EndIf
      *obj\textoPos+*obj\textoEnviado
      If *obj\textoPos=Len(*obj\colaTexto) : *obj\textoFase=3 : EndIf
    Case "ESCRIBIR_LISTO"
      If Val(TD1_Campo(cuerpo,"CARACTERES"))<>Len(*obj\colaTexto) Or TD1_Campo(cuerpo,"HID")<>"ESPERA_BOOT" : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Preparación USB incoherente; trabajo cancelado.") : ProcedureReturn : EndIf
      *obj\textoFase=4 : *obj\sesion\siguiente=0
      Visualizacion_Avisar(*obj,"Texto completo preparado. Abre el Bloc de notas o documento y pulsa una vez BOOT: iniciará TODO el texto. Tienes 60 s; doble clic o pulsación larga cancelan.")
    Case "ESCRIBIR_CANCELAR"
      *obj\colaTexto="" : *obj\textoFase=0 : *obj\textoCancelar=0 : Visualizacion_Avisar(*obj,"Trabajo USB cancelado. No se repite el texto.")
    Case "ORIENTACION"
      *obj\sesion\siguiente=0 : Visualizacion_Avisar(*obj,"Orientación de pantalla guardada sin cambiar la red.")
    Case "BRILLO"
      *obj\brilloFase=2 : *obj\sesion\siguiente=ElapsedMilliseconds()+1200
      Visualizacion_Avisar(*obj,"Brillo aceptado. Comprobando la consigna y el PWM efectivo…")
    Case "LUZ" : *obj\luzLeida=0 : *obj\sesion\siguiente=0 : Visualizacion_Avisar(*obj,"Iluminación guardada. El estado y la temperatura ajustan su intensidad efectiva.")
    Case "CONFIG_EDITAR" : *obj\edicion=2
    Case "PANTALLA_INICIO","PANTALLA_BLOQUE","PANTALLA_FIN"
      If Not Contenido_Aceptar(@*obj\contenido,verbo,cuerpo) : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Acuse de pantalla incoherente. Se cancela el control.") : ProcedureReturn : EndIf
      SetGadgetState(#ContenidoProgreso,*obj\contenido\posicion) : SetGadgetText(#PantallaInfo,Str(*obj\contenido\posicion)+" / "+Str(#TFT_BYTES)+" bytes confirmados")
      If *obj\contenido\fase=4 : Visualizacion_Avisar(*obj,"Contenido aceptado y presentado automáticamente. Si espera una confirmación BOOT, se mostrará después; su duración cuenta mientras está visible.") : EndIf
  EndSelect
EndProcedure
Procedure Aplicacion_AbrirCanal(*obj.AplicacionEstado)
  Puerto_ConfigurarWifi(@*obj\sesion\puerto) : *obj\destinoSesion=Trim(GetGadgetText(#WifiIP))
  If Trim(GetGadgetText(#OrigenControl))<>"" And Not Puerto_DireccionValida(Trim(GetGadgetText(#OrigenControl)))
    Visualizacion_Avisar(*obj,"La IP local del PC no es válida. Deja el campo vacío para selección automática.") : ProcedureReturn
  EndIf
  If Not Puerto_DireccionValida(*obj\destinoSesion)
    Visualizacion_Avisar(*obj,"Introduce una IPv4 local válida del T-Dongle.") : ProcedureReturn
  EndIf
  If Puerto_Intentar(@*obj\intento,*obj\destinoSesion,Trim(GetGadgetText(#OrigenControl)))
    Visualizacion_Avisar(*obj,"Abriendo el control por WiFi…")
  Else
    Visualizacion_Avisar(*obj,"No se pudo iniciar la conexión; espera a que termine el intento anterior.")
  EndIf
EndProcedure
Procedure.b Aplicacion_SiguienteRuta(*obj.AplicacionEstado)
  Protected ip.s=Ruta_Siguiente(@*obj\plan)
  If ip="" : ProcedureReturn #False : EndIf
  SetGadgetText(#WifiIP,ip)
  Aplicacion_AbrirCanal(*obj)
  ProcedureReturn #True
EndProcedure
Procedure Aplicacion_Planificar(*obj.AplicacionEstado,descubierta.b)
  Protected ap.s=#TD_IP_AP,lan.s="",directa.b=Bool(Puerto_SubredAP(Puerto_IPRutaAP())),ambigua.b
  If descubierta
    lan=*obj\busqueda\ipLAN : ambigua=Bool(*obj\busqueda\cantidadLAN>1)
    If *obj\busqueda\ipAP="" And Not directa : ap="" : EndIf
  EndIf
  ; Solo una direccion LAN descubierta; si la hay ambigua, no elegir una al azar.
  ; Para recuperar, las IP recordadas proceden de un estado autenticado.
  If lan="" And *obj\reconectando And Not ambigua : lan=*obj\ipLAN : EndIf
  Ruta_Preparar(@*obj\plan,directa,ap,lan,*obj\ipManualConexion,ambigua)
  If Not Aplicacion_SiguienteRuta(*obj) : Visualizacion_Avisar(*obj,"No hay una dirección inequívoca. Indica la IP de la TFT.") : EndIf
EndProcedure
Procedure.b Aplicacion_APLibre(*obj.AplicacionEstado)
  If Not *obj\sesion\seguro\vinculada Or Not *obj\reserva\vinculada Or GetGadgetState(#AutoReconectar)<>1 Or Not *obj\ultimaMuestra Or ElapsedMilliseconds()-*obj\ultimaMuestra>=6000 : ProcedureReturn #False : EndIf
  If *obj\sesion\pendiente Or *obj\ordenPendiente<>"" Or *obj\brilloFase Or *obj\colaTexto<>"" Or *obj\textoFase Or *obj\textoCancelar Or *obj\edicion Or *obj\cambioRedEsperado Or *obj\salidaSolicitada Or (*obj\contenido\fase>=1 And *obj\contenido\fase<=3) : ProcedureReturn #False : EndIf
  If Not FindString("|LISTO|FIN_INFORMES|CANCELADO|CADUCADO|ERROR|ERROR_USB|ESPERA_USB|","|"+TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")+"|") : ProcedureReturn #False : EndIf
  If TD1_ValorEstado(@*obj\indiceEstado,"TFT_REMOTA")<>"REPOSO" And Not (TD1_ValorEstado(@*obj\indiceEstado,"TFT_REMOTA")="VISIBLE" And *obj\contenido\fase=4 And *obj\contenido\duracion=0) : ProcedureReturn #False : EndIf
  ProcedureReturn Bool(TD1_ValorEstado(@*obj\indiceEstado,"AP")="1")
EndProcedure
Procedure Aplicacion_PreferirAP(*obj.AplicacionEstado,manual.b)
  Protected ap.s=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP"),ssid.s=TD1_ValorEstado(@*obj\indiceEstado,"AP_SSID"),ret.i
  If Trim(GetGadgetText(#OrigenControl))<>""
    If manual : Visualizacion_Avisar(*obj,"El origen TCP está fijado. Desconecta y deja IP local vacía para cambiar de AP.") : EndIf
    ProcedureReturn
  EndIf
  If Not Aplicacion_APLibre(*obj)
    If manual : Visualizacion_Avisar(*obj,"Espera a que termine el trabajo, cierra un salvapantallas no confirmado como permanente y activa la recuperación automática antes de cambiar de AP.") : EndIf
    ProcedureReturn
  EndIf
  Enlace_Consultar(@*obj\enlace)
  If *obj\enlace\error Or *obj\enlace\numero<>1
    If manual : Visualizacion_Avisar(*obj,"No se puede comprobar el BSSID de Windows. Autoriza Ubicación si lo deseas o utiliza un SSID distinto para el repetidor. Se conserva LAN.") : EndIf
    ProcedureReturn
  EndIf
  If UCase(*obj\enlace\bssid)=UCase(ap)
    If manual : Visualizacion_Avisar(*obj,"El PC ya está asociado al BSSID del T-Dongle; se verificará la ruta directa.") : EndIf
    ProcedureReturn
  EndIf
  If *obj\enlace\ssidHex<>ssid Or Not Enlace_MacValida(ap)
    If manual : Visualizacion_Avisar(*obj,"La red actual no coincide con la emitida por el T-Dongle. Elige su SSID en Windows si quieres conexión directa; LAN sigue disponible.") : EndIf
    ProcedureReturn
  EndIf
  If *obj\cambioAPSolicitado : ProcedureReturn : EndIf
  If Not manual And ElapsedMilliseconds()<*obj\proximoCambioAP : ProcedureReturn : EndIf
  *obj\preferenciaIntentada=1 : *obj\proximoCambioAP=ElapsedMilliseconds()+120000
  ret=Enlace_SolicitarAP(@*obj\enlace,ap,ssid)
  If ret=0
    *obj\objetivoBSSID=ap : *obj\cambioAPSolicitado=ElapsedMilliseconds()
    Visualizacion_Avisar(*obj,"Windows ha aceptado solicitar el BSSID "+Enlace_MacTexto(ap)+". Pendiente de confirmar asociación; el vínculo se recuperará si cambia la conexión.")
  Else
    Visualizacion_Avisar(*obj,"Windows no ha iniciado el cambio de AP ("+Str(ret)+"). Se conserva el acceso por LAN.")
  EndIf
EndProcedure
Procedure Aplicacion_Paso(*obj.AplicacionEstado,evento.i)
  Protected texto.s,error.s,ruta.s,orden.OrdenPantalla,n.i,conexion.i,resultadoConexion.i,ahora.q=ElapsedMilliseconds(),asociacionCompatible.b,libreRuta.b
  Select evento
    Case #PB_Event_SizeWindow : Interfaz_Redimensionar(*obj)
    Case #PB_Event_CloseWindow
      PostEvent(#PB_Event_Menu,#Ventana,#BandejaSalir)
    Case #PB_Event_SysTray
      If EventType()=#PB_EventType_LeftDoubleClick : HideWindow(#Ventana,0) : SetWindowState(#Ventana,#PB_Window_Normal) : *obj\oculta=0 : EndIf
    Case #PB_Event_Menu
      Select EventMenu()
        Case #BandejaMostrar,#BandejaNotas
          HideWindow(#Ventana,0) : SetWindowState(#Ventana,#PB_Window_Normal) : *obj\oculta=0
          If EventMenu()=#BandejaNotas : Interfaz_Pagina(*obj,1) : EndIf
        Case #BandejaCancelar : If *obj\colaTexto<>"" : *obj\textoCancelar=1 : EndIf
        Case #BandejaDesconectar : Transporte_Cerrar(*obj)
        Case #BandejaCompilar
          If *obj\colaTexto="" And Not *obj\sesion\pendiente And Not (*obj\contenido\fase>=1 And *obj\contenido\fase<=3) : Estilo_Compilar() : EndIf
        Case #BandejaSalir
          If *obj\colaTexto<>""
            *obj\salidaSolicitada=1 : *obj\textoCancelar=1
            Visualizacion_Avisar(*obj,"Se cancela el documento antes de cerrar. La confirmación de salida se mostrará tras el acuse.") : ProcedureReturn
          EndIf
          If Documento_Normalizar(GetGadgetText(#HidTexto))<>Documento_Normalizar(*obj\guardadoDocumento) And GetGadgetText(#HidTexto)<>""
            If MessageRequester("Notas sin guardar","¿Deseas salir sin guardar las notas?",#PB_MessageRequester_YesNo)<>#PB_MessageRequester_Yes : ProcedureReturn : EndIf
          EndIf
          *obj\salir=1
      EndSelect
    Case #PB_Event_Gadget
      If *obj\cambioAPSolicitado
        Select EventGadget()
          Case #HidEnviar,#PantallaEnviar,#Configurar,#Clonar,#AplicarPotencia,#AplicarBrillo,#WifiAplicarPagina,#GirarPantalla,#LuzAplicar,#Probar
            Visualizacion_Avisar(*obj,"Espera a que se confirme el cambio de AP antes de enviar una orden.") : ProcedureReturn
        EndSelect
      EndIf
      Select EventGadget()
        Case #Pestanas
          If EventType()=#PB_EventType_Change : *obj\paginaUI=GetGadgetState(#Pestanas) : Radar_Dibujar(*obj) : EndIf
        Case #AyudaVPNCopiar
          SetClipboardText(#VPN_WIREGUARD_IPV4)
          Visualizacion_Avisar(*obj,"Línea AllowedIPs copiada. Consulta la advertencia de seguridad de Ayuda VPN.")
        Case #AyudaVPNVolver : Interfaz_Pagina(*obj,0) : Radar_Dibujar(*obj)
        Case #AutoReconectar
          If GetGadgetState(#AutoReconectar)=0
            Seguro_Cerrar(@*obj\reserva) : *obj\reconectando=0 : *obj\reanudarHasta=0
          ElseIf *obj\sesion\seguro\vinculada
            Transporte_ConservarClave(*obj)
          EndIf
        Case #PreferirAP : *obj\preferenciaIntentada=0
        Case #ForzarAP
          If Aplicacion_APLibre(*obj) : Aplicacion_PreferirAP(*obj,#True)
          Else : *obj\peticionManualHasta=ahora+15000 : Visualizacion_Avisar(*obj,"Cambio de AP solicitado; esperando una pausa segura del control.") : EndIf
        Case #GirarPantalla : Transporte_Enviar(*obj,"ORIENTACION",Str(1-Val(TD1_ValorEstado(@*obj\indiceEstado,"TFT_GIRO"))))
        Case #Minimizar : If *obj\bandeja : HideWindow(#Ventana,1) : *obj\oculta=1 : EndIf
        Case #DetenerTodo : Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Control desconectado; se cancelan los envíos pendientes y el repetidor continúa autónomo.")
        Case #BuscarTD
          If *obj\intento\hilo Or *obj\sesion\abierto Or *obj\reconectando : ProcedureReturn : EndIf
          If Busqueda_Iniciar(@*obj\busqueda,Trim(GetGadgetText(#WifiIP))) : SetGadgetText(#DescubrimientoInfo,"Buscando durante dos segundos…") : Else : Estado_Registrar(*obj,*obj\busqueda\detalle) : Visualizacion_Avisar(*obj,"No se pudo iniciar la búsqueda. Puedes introducir la IP de la TFT.") : EndIf
        Case #PermisosWifi
          CompilerIf #PB_Compiler_OS=#PB_OS_Windows
            RunProgram("explorer.exe","ms-settings:privacy-location","")
          CompilerEndIf
          Visualizacion_Avisar(*obj,"Windows puede exigir permiso de Ubicación para consultar SSID/BSSID. Puedes decidirlo en sus ajustes; el control WiFi no depende de esa lectura.")
        Case #LuzAplicar
          If GetGadgetState(#LuzModo)>=0 And GetGadgetState(#LuzNivel)>=0 : Transporte_Enviar(*obj,"LUZ",Str(GetGadgetState(#LuzModo))+" "+Str(GetGadgetState(#LuzNivel))) : EndIf
        Case #LuzActualizar : Visualizacion_LeerLuz(*obj)
        Case #AbrirWifiPC
          CompilerIf #PB_Compiler_OS=#PB_OS_Windows
            RunProgram("explorer.exe","ms-settings:network-wifi","")
          CompilerEndIf
          Visualizacion_Avisar(*obj,"Conecta el PC al AP del T-Dongle o a una red local accesible del router; introduce la clave de Vincular cliente y pulsa Conectar.")
        Case #WifiConectar
          *obj\codigoPendiente=Seguro_Pin(GetGadgetText(#ClaveVinculo))
          If Trim(GetGadgetText(#ClaveVinculo))<>"" And *obj\codigoPendiente="" : Visualizacion_Avisar(*obj,"La clave de control tiene diez caracteres. No es la contraseña WiFi de la TFT.") : ProcedureReturn : EndIf
          If Not *obj\sesion\abierto
            *obj\ipManualConexion=Trim(GetGadgetText(#WifiIP))
            ; Una IP LAN explícita se prueba primero sin depender de UDP.
            If GetGadgetState(#ConexionDirecta)=1 Or (Puerto_DireccionValida(*obj\ipManualConexion) And *obj\ipManualConexion<>#TD_IP_AP)
              Busqueda_Cerrar(@*obj\busqueda) : *obj\conectarBuscando=0
              ClearStructure(@*obj\plan,PlanRutas)
              Ruta_Agregar(@*obj\plan,*obj\ipManualConexion)
              If Not Aplicacion_SiguienteRuta(*obj) : Visualizacion_Avisar(*obj,"Introduce la IPv4 local que aparece en la TFT.") : EndIf
            ElseIf Busqueda_Iniciar(@*obj\busqueda,*obj\ipManualConexion)
              *obj\conectarBuscando=1 : Visualizacion_Avisar(*obj,"Buscando el T-Dongle en la red del PC…")
            Else
              Estado_Registrar(*obj,*obj\busqueda\detalle) : Aplicacion_Planificar(*obj,#False)
            EndIf
          ElseIf Not *obj\sesion\pendiente
            Transporte_Enviar(*obj,"HOLA")
          EndIf
        Case #HidEnviar
          error=Teclado_ErrorPreparado(GetGadgetText(#HidTexto))
          If error<>"" : Visualizacion_Avisar(*obj,error) : Else : *obj\colaTexto=Documento_Normalizar(GetGadgetText(#HidTexto)) : *obj\textoPos=0 : *obj\textoFase=1 : *obj\textoCancelar=0 : SetGadgetAttribute(#DocumentoProgreso,#PB_ProgressBar_Maximum,Len(*obj\colaTexto)) : SetGadgetState(#DocumentoProgreso,0) : Visualizacion_Avisar(*obj,"Cargando el texto completo. Espera al aviso de BOOT antes de pulsarlo; el repetidor continúa activo.") : EndIf
        Case #DocumentoNuevo
          If Documento_Normalizar(GetGadgetText(#HidTexto))<>Documento_Normalizar(*obj\guardadoDocumento) And GetGadgetText(#HidTexto)<>""
            If MessageRequester("Documento sin guardar","¿Deseas descartar los cambios de las notas?",#PB_MessageRequester_YesNo)<>#PB_MessageRequester_Yes : ProcedureReturn : EndIf
          EndIf
          SetGadgetText(#HidTexto,"") : *obj\rutaDocumento="" : *obj\guardadoDocumento=""
        Case #DocumentoAbrir
          If Documento_Normalizar(GetGadgetText(#HidTexto))<>Documento_Normalizar(*obj\guardadoDocumento) And GetGadgetText(#HidTexto)<>""
            If MessageRequester("Notas sin guardar","¿Deseas descartar los cambios y abrir otro archivo?",#PB_MessageRequester_YesNo)<>#PB_MessageRequester_Yes : ProcedureReturn : EndIf
          EndIf
          ruta=OpenFileRequester("Abrir notas TXT",*obj\rutaDocumento,"Texto|*.txt;*.log;*.csv;*.md|Todos|*.*",0)
          If ruta<>""
            Protected cargado.String
            error=Documento_Leer(ruta,@cargado)
            If error="" : SetGadgetText(#HidTexto,cargado\s) : *obj\rutaDocumento=ruta : *obj\guardadoDocumento=cargado\s : Visualizacion_Avisar(*obj,"Documento abierto para revisar. "+Documento_Error(cargado\s)) : Else : Visualizacion_Avisar(*obj,error) : EndIf
          EndIf
        Case #DocumentoGuardar
          ruta=SaveFileRequester("Guardar notas como UTF-8",*obj\rutaDocumento,"Texto UTF-8|*.txt",0)
          If ruta<>""
            error=Documento_Guardar(ruta,GetGadgetText(#HidTexto))
            If error="" : *obj\rutaDocumento=ruta : *obj\guardadoDocumento=GetGadgetText(#HidTexto) : Visualizacion_Avisar(*obj,"Documento guardado en UTF-8.") : Else : Visualizacion_Avisar(*obj,error) : EndIf
          EndIf
        Case #DocumentoAdaptar
          SetGadgetText(#HidTexto,Documento_Adaptar(GetGadgetText(#HidTexto))) : Visualizacion_Avisar(*obj,"Comillas, guiones y espacios tipográficos adaptados; revisa el resultado antes de cargarlo.")
        Case #HidCancelar : *obj\textoCancelar=1
        Case #ContenidoTipo
          If *obj\contenido\fase>=1 And *obj\contenido\fase<=3 : ProcedureReturn : EndIf
          If EventType()=#PB_EventType_Change
            *obj\contenido\preparado=0 : SetGadgetState(#ContenidoVista,0)
            Select GetGadgetState(#ContenidoTipo)
              Case 0 : SetGadgetState(#ContenidoPermanente,0) : Visualizacion_PrepararContenido(*obj)
              Case 1 : SetGadgetText(#ContenidoDetalle,"Elige una imagen PNG, JPEG o BMP.")
              Case 2 To #HISTORIAS_TOTAL+1
                n=GetGadgetState(#ContenidoTipo)-2
                SetGadgetState(#ContenidoPermanente,1) : error=Historia_Preparar(@*obj\contenido,n)
                If error="" : SetGadgetState(#ContenidoVista,ImageID(#ImagenAmpliada)) : SetGadgetText(#ContenidoDetalle,Historia_Detalle(n)+" Fondo previo; animación local y LED Ambiente.") : Else : SetGadgetText(#ContenidoDetalle,error) : EndIf
            EndSelect
          EndIf
        Case #ContenidoTexto
          If GetGadgetState(#ContenidoTipo)=0 And EventType()=#PB_EventType_Change : Visualizacion_PrepararContenido(*obj) : EndIf
        Case #ContenidoTamano,#ContenidoX,#ContenidoY
          If GetGadgetState(#ContenidoTipo)=0 And Not (*obj\contenido\fase>=1 And *obj\contenido\fase<=3) : Visualizacion_PrepararContenido(*obj) : EndIf
        Case #ContenidoCargar
          If *obj\sesion\pendiente Or *obj\colaTexto<>"" Or GetGadgetState(#ContenidoTipo)<>1 Or (*obj\contenido\fase>=1 And *obj\contenido\fase<=3) : ProcedureReturn : EndIf
          ruta=OpenFileRequester("Imagen para la TFT","","Imágenes|*.png;*.jpg;*.jpeg;*.bmp",0)
          If ruta<>"" : error=Imagen_Cargar(@*obj\contenido,ruta) : If error="" : SetGadgetState(#ContenidoVista,ImageID(#ImagenAmpliada)) : SetGadgetText(#ContenidoDetalle,GetFilePart(ruta)) : Else : Visualizacion_Avisar(*obj,error) : EndIf : EndIf
        Case #PantallaEnviar
          If *obj\contenido\fase>=1 And *obj\contenido\fase<=3 : ProcedureReturn : EndIf
          If GetGadgetState(#ContenidoTipo)=0 : Visualizacion_PrepararContenido(*obj) : EndIf
          n=GetGadgetState(#ContenidoDuracion)*1000 : If GetGadgetState(#ContenidoTipo)<>0 And GetGadgetState(#ContenidoPermanente) : n=0 : EndIf
          If Contenido_Iniciar(@*obj\contenido,*obj\sesion\seguro\accion,n) : SetGadgetState(#ContenidoProgreso,0) : Visualizacion_Avisar(*obj,"Enviando contenido por la sesión vinculada.") : EndIf
        Case #WifiAplicarPagina : Transporte_Enviar(*obj,"PAGINA",Str(GetGadgetState(#WifiPagina)))
        Case #LeerPerfil : Transporte_Enviar(*obj,"PERFIL")
        Case #Configurar : Visualizacion_Configurar(*obj)
        Case #Clonar : Visualizacion_Configurar(*obj,#True)
        Case #Brillo
          If EventType()=#PB_EventType_Change And Not *obj\brilloFase : *obj\brilloEditado=1 : EndIf
        Case #AplicarBrillo
          n=GetGadgetState(#Brillo)
          If n>=0 And n<CountGadgetItems(#Brillo) And Visualizacion_BrilloDisponible(*obj)
            *obj\brilloPedido=GetGadgetItemData(#Brillo,n)
            If Transporte_Enviar(*obj,"BRILLO",Str(*obj\brilloPedido))
              *obj\brilloFase=1 : Visualizacion_Avisar(*obj,"Solicitando brillo "+Str(Visualizacion_PorcentajeBrillo(*obj\brilloPedido))+" %…")
            Else
              Visualizacion_Avisar(*obj,"No se ha podido enviar el ajuste de brillo. Comprueba el control y vuelve a pulsar Aplicar.")
            EndIf
          EndIf
        Case #AplicarPotencia : n=GetGadgetState(#Potencia) : If n>=0 And n<6 : Transporte_Enviar(*obj,"POTENCIA",Str(TD_Potencia4(n))) : EndIf
        Case #MedidaRegistrar : Visualizacion_RegistrarMedida(*obj)
        Case #MedidaLimpiar : ClearStructure(@*obj\directa,MedidaEnlace) : ClearStructure(@*obj\repetida,MedidaEnlace) : Visualizacion_Medidas(*obj)
        Case #Guardar : Visualizacion_Guardar(*obj)
        Case #Probar : Transporte_Enviar(*obj,"INTERNET_PROBAR")
      EndSelect
  EndSelect
  resultadoConexion=Puerto_RecogerIntento(@*obj\intento,@conexion)
  If resultadoConexion>0 And *obj\intento\detalle<>"" : Estado_Registrar(*obj,*obj\intento\detalle) : EndIf
  If resultadoConexion=2
    *obj\sesion\puerto\identificador=conexion : *obj\sesion\puerto\abierto=1 : Puerto_SinDemora(conexion)
    *obj\ipLocalSesion=Puerto_IPSocket(ConnectionID(conexion))
    Estado_Registrar(*obj,"TCP: "+*obj\ipLocalSesion+" → "+*obj\destinoSesion+" (pendiente de autenticar).")
    *obj\sesion\abierto=1 : *obj\sesion\listo=0 : *obj\sesion\perfilLeido=0 : TD1_Reiniciar(@*obj\sesion\lector)
    Transporte_Enviar(*obj,"HOLA")
  ElseIf resultadoConexion=1 And Not *obj\intento\anulado
    Estado_Registrar(*obj,"Sin respuesta TCP en "+*obj\destinoSesion+".")
    If Aplicacion_SiguienteRuta(*obj)
      ; Se conserva el PIN y se prueba otra ruta sin intervención del usuario.
    ElseIf *obj\reconectando
      *obj\siguienteIntento=ahora+4000
    Else
      Visualizacion_Avisar(*obj,"No hay respuesta TCP. Comprueba IP de la TFT y cortafuegos. Si usas VPN, consulta la pestaña Ayuda VPN.")
    EndIf
  EndIf
  Transporte_Atender(*obj)
  If ahora-*obj\ultimaConsultaEnlace>=2000
    Enlace_Consultar(@*obj\enlace) : *obj\ultimaConsultaEnlace=ahora : Visualizacion_Redes(*obj) : Radar_Dibujar(*obj)
    If *obj\enlace\error=0 And *obj\enlace\numero=1
      If *obj\ultimoBssid<>"" And *obj\ultimoBssid<>*obj\enlace\bssid
        Estado_Registrar(*obj,"El PC ha cambiado de AP. El SSID común no garantiza conservar la IP ni la sesión; no se reenvía texto automáticamente.")
        If *obj\colaTexto="" : SetGadgetText(#AvisoGlobal,"El PC ha cambiado de punto de acceso. Revisa RED ORIGINAL / REPETIDA; si se corta el canal, se intentará recuperar automáticamente.") : EndIf
      EndIf
      *obj\ultimoBssid=*obj\enlace\bssid
    EndIf
  EndIf
  If (*obj\directa\valida Or *obj\repetida\valida) And ahora-*obj\ultimaComparacion>=1000 : *obj\ultimaComparacion=ahora : Visualizacion_Medidas(*obj) : EndIf
  If Busqueda_Paso(@*obj\busqueda)
    If *obj\busqueda\detalle<>"" : Estado_Registrar(*obj,*obj\busqueda\detalle) : EndIf
    If *obj\busqueda\ip<>""
      SetGadgetText(#WifiIP,*obj\busqueda\ip) : SetGadgetText(#DescubrimientoInfo,"Ruta encontrada: "+*obj\busqueda\ip+". AP/LAN se confirma al autenticar.")
    Else
      SetGadgetText(#DescubrimientoInfo,"Sin ruta inequívoca; se conserva la IP indicada. "+*obj\busqueda\error)
    EndIf
    If *obj\conectarBuscando : *obj\conectarBuscando=0 : Aplicacion_Planificar(*obj,#True) : EndIf
  EndIf
  If *obj\reconectando
    If ahora>=*obj\reanudarHasta
      Transporte_Cerrar(*obj) : Visualizacion_Avisar(*obj,"Terminó el plazo de recuperación. Doble clic BOOT para una clave nueva; no reconfigures el WiFi.")
    ElseIf Not *obj\sesion\abierto And Not *obj\intento\hilo And Not *obj\busqueda\conexion And ahora>=*obj\siguienteIntento
      *obj\intentosConexion+1 : *obj\siguienteIntento=ahora+6000
      If Trim(GetGadgetText(#OrigenControl))<>""
        ClearStructure(@*obj\plan,PlanRutas) : Ruta_Agregar(@*obj\plan,*obj\destinoSesion)
        Aplicacion_SiguienteRuta(*obj)
      ElseIf *obj\intentosConexion%3=0 And GetGadgetState(#ConexionDirecta)<>1
        If Busqueda_Iniciar(@*obj\busqueda,*obj\ipLAN) : *obj\conectarBuscando=1 : Else : Aplicacion_Planificar(*obj,#False) : EndIf
      Else
        *obj\ipManualConexion=*obj\destinoSesion
        Aplicacion_Planificar(*obj,#False)
      EndIf
    EndIf
  EndIf
  If *obj\peticionManualHasta
    If ahora>=*obj\peticionManualHasta
      *obj\peticionManualHasta=0 : Visualizacion_Avisar(*obj,"Cambio aplazado: termina los trabajos pendientes y, si es necesario, cierra el salvapantallas con BOOT. Puedes reintentar.")
    ElseIf Aplicacion_APLibre(*obj)
      *obj\peticionManualHasta=0 : Aplicacion_PreferirAP(*obj,#True)
    EndIf
  EndIf
  ; La solicitud de BSSID es opcional; la ruta TCP se verifica por separado.
  ; Si el AP se hace accesible localmente de forma sostenida,
  ; migrar una vez en reposo, con la reserva criptográfica y sin trabajo pendiente.
  If ahora>=*obj\siguientePruebaRuta
    *obj\siguientePruebaRuta=ahora+2000
    If *obj\cambioAPSolicitado
      If *obj\enlace\error=0 And *obj\enlace\numero=1 And UCase(*obj\enlace\bssid)=UCase(*obj\objetivoBSSID)
        *obj\cambioAPSolicitado=0 : *obj\objetivoBSSID="" : Estado_Registrar(*obj,"BSSID del T-Dongle confirmado por Windows.")
      ElseIf ahora-*obj\cambioAPSolicitado>=30000
        *obj\cambioAPSolicitado=0 : *obj\objetivoBSSID="" : Visualizacion_Avisar(*obj,"No se confirmó el BSSID solicitado en 30 s. Se conserva la ruta disponible; puedes reintentar o usar un SSID distinto.")
      EndIf
    ElseIf *obj\enlace\error=0 And *obj\enlace\numero=1 And *obj\sesion\seguro\vinculada And *obj\ultimaMuestra And ahora-*obj\ultimaMuestra<6000
      If UCase(*obj\enlace\bssid)=UCase(TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP")) And Enlace_MacValida(*obj\enlace\bssid)
        *obj\preferenciaIntentada=0
      ElseIf GetGadgetState(#PreferirAP)=1 And Not *obj\preferenciaIntentada And *obj\enlace\ssidHex=TD1_ValorEstado(@*obj\indiceEstado,"AP_SSID")
        Aplicacion_PreferirAP(*obj,#False)
      EndIf
    EndIf
    If Trim(GetGadgetText(#OrigenControl))="" And *obj\sesion\seguro\vinculada And *obj\ultimaMuestra And ahora-*obj\ultimaMuestra<6000 And TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="0" And *obj\ipAP=#TD_IP_AP
      asociacionCompatible=Bool(*obj\enlace\error Or *obj\enlace\numero<>1 Or *obj\enlace\bssid=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP"))
      If asociacionCompatible And Puerto_SubredAP(Puerto_IPRutaAP()) And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1"
        If Not *obj\desdeRutaAP : *obj\desdeRutaAP=ahora : EndIf
      Else
        *obj\desdeRutaAP=0 : *obj\cambioRutaIntentado=0
      EndIf
    Else
      *obj\desdeRutaAP=0
      If *obj\sesion\seguro\vinculada And TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="1" : *obj\cambioRutaIntentado=0 : EndIf
    EndIf
  EndIf
  If *obj\desdeRutaAP And ahora-*obj\desdeRutaAP>=10000 And Not *obj\cambioRutaIntentado
    libreRuta=Bool(GetGadgetState(#AutoReconectar)=1 And *obj\sesion\seguro\vinculada And Not *obj\sesion\pendiente And *obj\ordenPendiente="" And Not *obj\brilloFase And *obj\colaTexto="" And Not *obj\textoFase And Not *obj\textoCancelar And Not *obj\edicion And Not *obj\cambioRedEsperado And Not *obj\salidaSolicitada And (*obj\contenido\fase=0 Or *obj\contenido\fase=4) And *obj\ultimaMuestra And ahora-*obj\ultimaMuestra<6000 And TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="0" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1")
    texto=TD1_ValorEstado(@*obj\indiceEstado,"TFT_REMOTA")
    If texto="VISIBLE" And *obj\contenido\fase=4 And *obj\contenido\duracion=0 : texto="REPOSO" : EndIf
    If Ruta_MigracionSegura(*obj\desdeRutaAP,ahora,*obj\cambioRutaIntentado,*obj\reserva\vinculada,libreRuta,TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO"),texto)
      *obj\cambioRutaIntentado=1 : Transporte_Recuperar(*obj,"AP local disponible: cambiando el canal de control sin volver a vincular.")
    EndIf
  EndIf
  If *obj\edicion And ahora-*obj\edicionDesde>45000 : *obj\edicion=0 : *obj\sesion\perfilLeido=0 : Visualizacion_Avisar(*obj,"No se confirmó el cambio de red en 45 s. Se releerá el perfil sin repetir la orden.") : EndIf
  If *obj\sesion\seguro\vinculada And Not *obj\sesion\pendiente
    If *obj\textoCancelar
      Transporte_Enviar(*obj,"ESCRIBIR_CANCELAR")
    ElseIf *obj\ordenPendiente<>""
      texto=*obj\ordenPendiente : error=*obj\argumentosPendientes : *obj\ordenPendiente="" : *obj\argumentosPendientes=""
      If Not Transporte_Enviar(*obj,texto,error) And texto="BRILLO"
        *obj\brilloFase=0 : Visualizacion_Avisar(*obj,"No se ha podido enviar el ajuste de brillo pendiente. No se repite automáticamente.")
      EndIf
    ElseIf *obj\colaTexto<>"" And *obj\textoFase>=1 And *obj\textoFase<=3
      Select *obj\textoFase
        Case 1
          n=20 : If GetGadgetState(#DocumentoRitmo)=0 : n=8 : ElseIf GetGadgetState(#DocumentoRitmo)=2 : n=40 : EndIf
          Transporte_Enviar(*obj,"ESCRIBIR_INICIO",Str(Len(*obj\colaTexto))+" "+Str(n))
        Case 2
          texto=Mid(*obj\colaTexto,*obj\textoPos+1,64) : *obj\textoEnviado=Len(texto)
          Transporte_Enviar(*obj,"ESCRIBIR_BLOQUE",Str(*obj\textoPos)+" "+TD1_HexTexto(texto))
        Case 3 : Transporte_Enviar(*obj,"ESCRIBIR_LISTO")
      EndSelect
    ElseIf *obj\contenido\fase>=1 And *obj\contenido\fase<=3
      If Contenido_Siguiente(@*obj\contenido,@orden) : If Not Transporte_Enviar(*obj,orden\verbo,orden\argumentos) : Contenido_Cancelar(@*obj\contenido) : EndIf : EndIf
    EndIf
  EndIf
  If *obj\sesion\abierto And Not *obj\sesion\pendiente And ahora>=*obj\sesion\siguiente
    If Not *obj\sesion\seguro\vinculada : Transporte_Enviar(*obj,"HOLA") : ElseIf Not *obj\sesion\perfilLeido : Transporte_Enviar(*obj,"PERFIL") : Else : Transporte_Enviar(*obj,"ESTADO") : EndIf
  EndIf
  If *obj\colaTexto<>"" And *obj\sesion\siguiente>ahora+400 : *obj\sesion\siguiente=ahora+400 : EndIf
  If *obj\salidaSolicitada And *obj\colaTexto="" And Not *obj\sesion\pendiente
    *obj\salidaSolicitada=0 : PostEvent(#PB_Event_Menu,#Ventana,#BandejaSalir)
  EndIf
  If ahora-*obj\ultimaRevisionUI>=250 : *obj\ultimaRevisionUI=ahora : Visualizacion_ActualizarControles(*obj) : EndIf
EndProcedure
Procedure Aplicacion_Ejecutar(*obj.AplicacionEstado)
  Protected evento.i
  Repeat
    If *obj\sesion\pendiente Or *obj\contenido\fase=2 Or (*obj\textoFase>=1 And *obj\textoFase<=3) : evento=WaitWindowEvent(3) : Else : evento=WaitWindowEvent(20) : EndIf
    Aplicacion_Paso(*obj,evento)
  Until *obj\salir
  Busqueda_Cerrar(@*obj\busqueda) : Transporte_Cerrar(*obj) : Puerto_FinalizarIntento(@*obj\intento)
  If *obj\bandeja : RemoveSysTrayIcon(0) : EndIf
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows : If *obj\iconoVentana : DestroyIcon_(*obj\iconoVentana) : EndIf : CompilerEndIf
EndProcedure
