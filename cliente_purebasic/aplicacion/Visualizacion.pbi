Declare.b Transporte_Enviar(*obj.AplicacionEstado,verbo.s,args.s="")
Procedure Visualizacion_Avisar(*obj.AplicacionEstado,texto.s)
  If GetGadgetText(#AvisoGlobal)<>texto : SetGadgetText(#AvisoGlobal,texto) : Estado_Registrar(*obj,texto) : EndIf
EndProcedure
Procedure.s Teclado_ErrorPreparado(texto.s)
  ProcedureReturn Documento_Error(Documento_Normalizar(texto))
EndProcedure
Procedure Visualizacion_Texto(id.i,texto.s)
  If GetGadgetText(id)<>texto : SetGadgetText(id,texto) : EndIf
EndProcedure
Procedure Visualizacion_Redes(*obj.AplicacionEstado)
  Protected actual=Bool(*obj\sesion\seguro\vinculada And *obj\ultimaMuestra And ElapsedMilliseconds()-*obj\ultimaMuestra<6000)
  Protected ap.s=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP"),origen.s=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_ORIGEN"),tipo.i,color.i=$555555
  tipo=Enlace_Clasificar(@*obj\enlace,ap,origen,actual,TD1_ValorEstado(@*obj\indiceEstado,"ORIGEN_SSID"))
  If actual
    Visualizacion_Texto(#Asociacion,Ruta_Descripcion(Bool(TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="1"),*obj\ipLocalSesion,Bool(TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1")))
    If TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="1" : color=$587700 : Else : color=$176390 : EndIf
  Else
    Visualizacion_Texto(#Asociacion,Enlace_Titulo(tipo))
  EndIf
  If Not actual
    If tipo=#Enlace_Repetida : color=$587700 : ElseIf tipo=#Enlace_Original : color=$A04E1B : ElseIf tipo=#Enlace_Permiso Or tipo=#Enlace_OtroMismoSSID : color=$176390 : EndIf
  EndIf
  SetGadgetColor(#Asociacion,#PB_Gadget_FrontColor,color)
  If *obj\enlace\error=0 And *obj\enlace\numero=1
    Visualizacion_Texto(#RedPC,"WiFi del PC: "+*obj\enlace\ssid+"   ·   BSSID "+Enlace_MacTexto(*obj\enlace\bssid))
  Else
    If *obj\enlace\error
      Visualizacion_Texto(#RedPC,"WiFi del PC: consulta no disponible")
    ElseIf *obj\enlace\numero>1
      Visualizacion_Texto(#RedPC,"WiFi del PC: "+Str(*obj\enlace\numero)+" interfaces conectadas; asociación de control sin determinar")
    Else
      Visualizacion_Texto(#RedPC,"WiFi del PC: sin asociación")
    EndIf
  EndIf
  If actual
    If TD1_ValorEstado(@*obj\indiceEstado,"WIFI")="1"
      Visualizacion_Texto(#RedOrigen,"Origen del T-Dongle (router): "+TD1_DesdeHex(TD1_ValorEstado(@*obj\indiceEstado,"ORIGEN_SSID"))+" · IP "+TD1_ValorEstado(@*obj\indiceEstado,"IP")+" · BSSID "+Enlace_MacTexto(origen))
    Else
      Visualizacion_Texto(#RedOrigen,"Origen del T-Dongle: sin enlace. Perfil guardado: "+*obj\entradaGuardada)
    EndIf
    Visualizacion_Texto(#RedEmitida,"WiFi emitida por T-Dongle: "+TD1_DesdeHex(TD1_ValorEstado(@*obj\indiceEstado,"AP_SSID"))+"   ·   "+StringField("AP apagado|AP activo",Bool(TD1_ValorEstado(@*obj\indiceEstado,"AP")="1")+1,"|")+" · BSSID "+Enlace_MacTexto(ap))
  Else
    Visualizacion_Texto(#RedOrigen,"Origen del T-Dongle: pendiente de una lectura actual") : Visualizacion_Texto(#RedEmitida,"WiFi emitida por T-Dongle: pendiente de una lectura actual")
  EndIf
  Visualizacion_Texto(#EnlaceInfo,Enlace_Descripcion(@*obj\enlace,ap,origen,actual,TD1_ValorEstado(@*obj\indiceEstado,"ORIGEN_SSID")))
EndProcedure
Procedure Visualizacion_LeerLuz(*obj.AplicacionEstado)
  If Not *obj\ultimaMuestra : ProcedureReturn : EndIf
  SetGadgetState(#LuzModo,Val(TD1_ValorEstado(@*obj\indiceEstado,"LED_MODO")))
  SetGadgetState(#LuzNivel,Val(TD1_ValorEstado(@*obj\indiceEstado,"LED_NIVEL"))) : *obj\luzLeida=1
EndProcedure
Procedure.i Visualizacion_PorcentajeBrillo(pwm.i)
  ProcedureReturn (pwm*100+127)/255
EndProcedure
Procedure.b Visualizacion_BrilloDisponible(*obj.AplicacionEstado)
  ; ESTADO/PERFIL son sondeos, no trabajos: una orden puede esperar su acuse.
  If Not *obj\sesion\abierto Or Not *obj\sesion\listo Or Not *obj\sesion\seguro\vinculada : ProcedureReturn #False : EndIf
  If Not *obj\ultimaMuestra Or ElapsedMilliseconds()-*obj\ultimaMuestra>=6000 : ProcedureReturn #False : EndIf
  If *obj\brilloFase Or *obj\ordenPendiente<>"" Or *obj\cambioAPSolicitado Or *obj\edicion Or *obj\cambioRedEsperado Or *obj\salidaSolicitada : ProcedureReturn #False : EndIf
  If *obj\colaTexto<>"" Or *obj\textoFase Or *obj\textoCancelar Or (*obj\contenido\fase>=1 And *obj\contenido\fase<=3) : ProcedureReturn #False : EndIf
  ProcedureReturn Bool(Not *obj\sesion\pendiente Or *obj\sesion\verboPendiente="ESTADO" Or *obj\sesion\verboPendiente="PERFIL")
EndProcedure
Procedure Visualizacion_LeerBrillo(*obj.AplicacionEstado)
  Protected pedido.i=Val(TD1_ValorEstado(@*obj\indiceEstado,"BRILLO_MAX")),i.i,actual.i=GetGadgetState(#Brillo)
  If *obj\brilloEditado Or *obj\brilloFase : ProcedureReturn : EndIf
  For i=0 To CountGadgetItems(#Brillo)-1
    If GetGadgetItemData(#Brillo,i)=pedido
      If actual<>i : SetGadgetState(#Brillo,i) : EndIf
      ProcedureReturn
    EndIf
  Next
  If actual<>-1 : SetGadgetState(#Brillo,-1) : EndIf
EndProcedure
Procedure Visualizacion_ActualizarControles(*obj.AplicacionEstado)
  Protected vinculada=Bool(*obj\sesion\abierto And *obj\sesion\listo And *obj\sesion\seguro\vinculada),libre=Bool(vinculada And Not *obj\sesion\pendiente And *obj\ordenPendiente="" And Not *obj\cambioAPSolicitado And Not *obj\brilloFase)
  Protected actual=Bool(vinculada And *obj\ultimaMuestra And ElapsedMilliseconds()-*obj\ultimaMuestra<6000)
  Protected enviando=Bool(*obj\contenido\fase>=1 And *obj\contenido\fase<=3),editando=Bool(*obj\edicion<>0)
  Visualizacion_Redes(*obj) : Estilo_Bandeja(*obj)
  DisableGadget(#GirarPantalla,1-Bool(libre And actual))
  DisableGadget(#Minimizar,1-*obj\bandeja)
  DisableGadget(#ForzarAP,1-Bool(actual And vinculada And Not *obj\cambioAPSolicitado And Not *obj\peticionManualHasta))
  If actual
    Protected pwm.i=Val(TD1_ValorEstado(@*obj\indiceEstado,"BRILLO")),pedido.i=Val(TD1_ValorEstado(@*obj\indiceEstado,"BRILLO_MAX")),infoBrillo.s
    infoBrillo="TFT: pedido "+Str(Visualizacion_PorcentajeBrillo(pedido))+" % · PWM "+Str(Visualizacion_PorcentajeBrillo(pwm))+" % · etapa "+TD1_ValorEstado(@*obj\indiceEstado,"ETAPA")
    If TD1_ValorEstado(@*obj\indiceEstado,"PWM_OK")<>"1" : infoBrillo+" · PWM no disponible"
    ElseIf TD1_ValorEstado(@*obj\indiceEstado,"TEMP_OK")<>"1" : infoBrillo+" · sensor no válido"
    ElseIf pwm<pedido : infoBrillo+" · limitado" : EndIf
    If *obj\brilloFase : infoBrillo+" · ajustando…" : EndIf
    Visualizacion_Texto(#BrilloEstado,infoBrillo)
  Else : Visualizacion_Texto(#BrilloEstado,"TFT: brillo efectivo pendiente de lectura.") : EndIf
  Protected tituloNotas.s=GetFilePart(*obj\rutaDocumento),documento.s=Documento_Normalizar(GetGadgetText(#HidTexto)),ritmo.i=20
  Documento_Resumir(@*obj\resumenDocumento,documento)
  If tituloNotas="" : tituloNotas="Notas nuevas" : EndIf
  If documento<>Documento_Normalizar(*obj\guardadoDocumento) : tituloNotas+" · cambios sin guardar" : EndIf
  Visualizacion_Texto(#ArchivoNotas,tituloNotas)
  Visualizacion_Texto(#ConexionInfo,"T-Dongle "+#TD_VERSION+" · "+*obj\destinoSesion+" · "+StringField("Desconectado|Vinculado",vinculada+1,"|"))
  If *obj\reconectando : Visualizacion_Texto(#ConexionInfo,"T-Dongle · recuperando radar automáticamente") : ElseIf *obj\sesion\abierto And Not vinculada : Visualizacion_Texto(#ConexionInfo,"TCP conectado. Falta vincular con la clave del menú local.") : EndIf
  If actual : Visualizacion_Texto(#Vigencia,"Lectura hace "+Str((ElapsedMilliseconds()-*obj\ultimaMuestra)/1000)+" s · NAT "+TD1_ValorEstado(@*obj\indiceEstado,"NAT")+" · HID "+TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")+" · Pantalla "+TD1_ValorEstado(@*obj\indiceEstado,"TFT_REMOTA")) : Else : Visualizacion_Texto(#Vigencia,"Sin lectura actual del dispositivo.") : EndIf
  DisableGadget(#DetenerTodo,1-Bool(*obj\sesion\abierto Or *obj\intento\hilo Or *obj\reconectando Or *obj\busqueda\conexion)) : DisableGadget(#WifiIP,*obj\sesion\abierto)
  DisableGadget(#WifiConectar,Bool(*obj\sesion\pendiente Or vinculada Or *obj\busqueda\conexion Or *obj\intento\hilo)) : DisableGadget(#BuscarTD,Bool(*obj\sesion\abierto Or *obj\busqueda\conexion Or *obj\intento\hilo Or *obj\reconectando))
  DisableGadget(#OrigenControl,Bool(*obj\sesion\abierto Or *obj\busqueda\conexion Or *obj\intento\hilo Or *obj\reconectando))
  DisableGadget(#ConexionDirecta,Bool(*obj\sesion\abierto Or *obj\busqueda\conexion Or *obj\intento\hilo Or *obj\reconectando))
  DisableGadget(#AbrirWifiPC,*obj\sesion\abierto)
  DisableGadget(#ClaveVinculo,Bool(vinculada Or *obj\conectarBuscando))
  DisableGadget(#HidEnviar,1-Bool(actual And libre And *obj\colaTexto="" And TD1_ValorEstado(@*obj\indiceEstado,"HID_PERMITIDO")="1" And FindString("|LISTO|FIN_INFORMES|CANCELADO|CADUCADO|","|"+TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")+"|")>0 And Not editando And *obj\resumenDocumento\error=""))
  DisableGadget(#HidCancelar,1-Bool(libre And *obj\colaTexto<>""))
  DisableGadget(#HidTexto,Bool(*obj\colaTexto<>""))
  Select GetGadgetState(#DocumentoRitmo) : Case 0 : ritmo=8 : Case 2 : ritmo=40 : EndSelect
  Visualizacion_Texto(#HidValidacion,Str(*obj\resumenDocumento\caracteres)+" caracteres · "+Str(*obj\resumenDocumento\bytes)+" / 32768 bytes · USB estimado: "+Str((*obj\resumenDocumento\pulsos*ritmo*2+999)/1000)+" s · "+*obj\resumenDocumento\error)
  DisableGadget(#DocumentoGuardar,Bool(*obj\colaTexto<>""))
  DisableGadget(#DocumentoNuevo,Bool(*obj\colaTexto<>"")) : DisableGadget(#DocumentoAbrir,Bool(*obj\colaTexto<>"")) : DisableGadget(#DocumentoAdaptar,Bool(*obj\colaTexto<>"")) : DisableGadget(#DocumentoRitmo,Bool(*obj\colaTexto<>""))
  DisableGadget(#PantallaEnviar,1-Bool(libre And actual And Not enviando And *obj\contenido\preparado And TD1_ValorEstado(@*obj\indiceEstado,"TFT_PERMITIDA")="1" And Val(TD1_ValorEstado(@*obj\indiceEstado,"ETAPA"))<5 And Not editando))
  DisableGadget(#WifiAplicarPagina,1-libre)
  DisableGadget(#ContenidoTipo,enviando) : DisableGadget(#ContenidoDuracion,Bool(enviando Or (GetGadgetState(#ContenidoTipo)<>0 And GetGadgetState(#ContenidoPermanente))))
  DisableGadget(#ContenidoTamano,Bool(enviando Or GetGadgetState(#ContenidoTipo)<>0)) : DisableGadget(#ContenidoX,Bool(enviando Or GetGadgetState(#ContenidoTipo)<>0)) : DisableGadget(#ContenidoY,Bool(enviando Or GetGadgetState(#ContenidoTipo)<>0))
  DisableGadget(#ContenidoPermanente,Bool(enviando Or GetGadgetState(#ContenidoTipo)=0))
  DisableGadget(#ContenidoTexto,Bool(enviando Or GetGadgetState(#ContenidoTipo)<>0)) : DisableGadget(#ContenidoCargar,Bool(enviando Or *obj\sesion\pendiente Or *obj\colaTexto<>"" Or GetGadgetState(#ContenidoTipo)<>1))
  DisableGadget(#Configurar,1-Bool(libre And *obj\sesion\perfilLeido And Not editando And *obj\colaTexto="" And Not enviando)) : DisableGadget(#Clonar,1-Bool(libre And *obj\sesion\perfilLeido And Not editando And *obj\colaTexto="" And Not enviando))
  DisableGadget(#Guardar,Bool(enviando Or *obj\colaTexto<>"" Or *obj\sesion\pendiente))
  DisableGadget(#LeerPerfil,1-Bool(libre And Not editando))
  DisableGadget(#Entrada,1-Bool(vinculada And Not editando)) : DisableGadget(#Salida,1-Bool(vinculada And Not editando))
  DisableGadget(#ClaveEntrada,1-Bool(vinculada And Not editando)) : DisableGadget(#ClaveSalida,1-Bool(vinculada And Not editando))
  DisableGadget(#LuzModo,1-libre) : DisableGadget(#LuzNivel,1-libre) : DisableGadget(#LuzAplicar,1-libre) : DisableGadget(#LuzActualizar,1-actual)
  Protected brilloDisponible.b=Visualizacion_BrilloDisponible(*obj)
  DisableGadget(#Brillo,1-brilloDisponible) : DisableGadget(#AplicarBrillo,1-Bool(brilloDisponible And GetGadgetState(#Brillo)>=0)) : DisableGadget(#AplicarPotencia,1-libre) : DisableGadget(#Probar,1-libre)
EndProcedure
Procedure Visualizacion_PublicarEstado(*obj.AplicacionEstado,cuerpo.s)
  Protected tx.s=TD1_ValorEstado(@*obj\indiceEstado,"TX4")
  If TD1_ValorEstado(@*obj\indiceEstado,"TX_OK")<>"1" : tx="?" : EndIf
  If tx<>*obj\ultimoTX
    *obj\ultimoTX=tx
    If tx="?"
      Estado_Registrar(*obj,"TX automático: lectura/aplicación no válida; error "+TD1_ValorEstado(@*obj\indiceEstado,"TX_ERR"))
    Else
      Estado_Registrar(*obj,"TX automático: "+StrD(Val(tx)/4.0,2)+" dBm · RSSI origen "+TD1_ValorEstado(@*obj\indiceEstado,"RSSI_ORIGEN")+" · RSSI AP "+TD1_ValorEstado(@*obj\indiceEstado,"RSSI_CLIENTE")+" · etapa "+TD1_ValorEstado(@*obj\indiceEstado,"ETAPA")+" · control "+StringField("LAN|AP",Val(TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP"))+1,"|"))
    EndIf
  EndIf
  Protected ruta.s=Ruta_Descripcion(Bool(TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP")="1"),*obj\ipLocalSesion,Bool(TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1"))
  If ruta<>*obj\rutaObservada
    *obj\rutaObservada=ruta : Estado_Registrar(*obj,ruta+" · TCP "+*obj\ipLocalSesion+" → "+*obj\destinoSesion)
  EndIf
  Protected muestraBrillo.s=TD1_ValorEstado(@*obj\indiceEstado,"BRILLO_MAX")+"/"+TD1_ValorEstado(@*obj\indiceEstado,"BRILLO")+"/"+TD1_ValorEstado(@*obj\indiceEstado,"ETAPA")+"/"+TD1_ValorEstado(@*obj\indiceEstado,"PWM_OK")+"/"+TD1_ValorEstado(@*obj\indiceEstado,"TEMP_OK")
  If muestraBrillo<>*obj\ultimoBrillo
    *obj\ultimoBrillo=muestraBrillo
    Estado_Registrar(*obj,"TFT: pedido/PWM/etapa/PWM_OK/TEMP_OK = "+muestraBrillo+" · TEMP10="+TD1_ValorEstado(@*obj\indiceEstado,"TEMP10"))
  EndIf
  *obj\ultimoEstado=cuerpo : *obj\ultimaMuestra=ElapsedMilliseconds()
  Visualizacion_LeerBrillo(*obj)
  SetGadgetText(#Estado,ReplaceString(cuerpo," ",#CRLF$))
  Visualizacion_Redes(*obj)
  If Not *obj\luzLeida : Visualizacion_LeerLuz(*obj) : EndIf
  Visualizacion_Texto(#LuzEstado,"En el dispositivo: "+StringField("Apagado|Discreto|Ambiente",Val(TD1_ValorEstado(@*obj\indiceEstado,"LED_MODO"))+1,"|")+" · Nivel "+TD1_ValorEstado(@*obj\indiceEstado,"LED_NIVEL")+" · "+TD1_ValorEstado(@*obj\indiceEstado,"LED_ESTADO")+" · RGB #"+TD1_ValorEstado(@*obj\indiceEstado,"LED_RGB"))
  Visualizacion_Texto(#GiroPantallaInfo,"TFT: "+StringField("normal|girada 180°",Val(TD1_ValorEstado(@*obj\indiceEstado,"TFT_GIRO"))+1,"|")+" · guardado")
  Visualizacion_Texto(#ResumenRendimiento,"NAT: "+TD1_ValorEstado(@*obj\indiceEstado,"NAT_CAMBIOS")+" cambios · cortes del origen: "+TD1_ValorEstado(@*obj\indiceEstado,"WIFI_CORTES")+" · motivo "+TD1_ValorEstado(@*obj\indiceEstado,"WIFI_MOTIVO")+#CRLF$+"RAM libre/mínima: "+TD1_ValorEstado(@*obj\indiceEstado,"MEM_LIBRE")+"/"+TD1_ValorEstado(@*obj\indiceEstado,"MEM_MIN")+" bytes · bloque mayor "+TD1_ValorEstado(@*obj\indiceEstado,"MEM_BLOQUE")+" · reinicio "+TD1_ValorEstado(@*obj\indiceEstado,"REINICIO")+" · búferes "+StringField("dinámicos|de rendimiento",Val(TD1_ValorEstado(@*obj\indiceEstado,"BUFFERS"))+1,"|")+#CRLF$+"Último cierre TCP: AP "+TD1_ValorEstado(@*obj\indiceEstado,"TCP_AP")+" · LAN "+TD1_ValorEstado(@*obj\indiceEstado,"TCP_LAN"))
  If *obj\colaTexto<>"" : SetGadgetState(#DocumentoProgreso,Val(TD1_ValorEstado(@*obj\indiceEstado,"HID_EMITIDOS"))) : EndIf
  Visualizacion_Texto(#HidEstado,"HID: "+TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")+" · Caracteres emitidos: "+TD1_ValorEstado(@*obj\indiceEstado,"HID_EMITIDOS")+" · Pulsaciones: "+TD1_ValorEstado(@*obj\indiceEstado,"HID_PULSOS")+" · NAT: "+TD1_ValorEstado(@*obj\indiceEstado,"NAT"))
EndProcedure
Procedure Visualizacion_PrepararContenido(*obj.AplicacionEstado)
  Protected error.s=Imagen_Mensaje(@*obj\contenido,GetGadgetText(#ContenidoTexto),GetGadgetState(#ContenidoTamano),GetGadgetState(#ContenidoX),GetGadgetState(#ContenidoY))
  If error="" : SetGadgetState(#ContenidoVista,ImageID(#ImagenAmpliada)) : error="Vista previa preparada." : Else : SetGadgetState(#ContenidoVista,0) : EndIf
  SetGadgetText(#ContenidoDetalle,error)
EndProcedure
Procedure Visualizacion_Configurar(*obj.AplicacionEstado,clonar.b=#False)
  If Not clonar And Trim(GetGadgetText(#Salida))="" : SetGadgetText(#Salida,Configuracion_NombreRepetido(GetGadgetText(#Entrada))) : EndIf
  Protected entrada.s=GetGadgetText(#Entrada),salida.s=GetGadgetText(#Salida),c1.s=GetGadgetText(#ClaveEntrada),c2.s=GetGadgetText(#ClaveSalida),error.s,args.s,copiarSalida.b
  copiarSalida=Bool(c2="" And (Not *obj\perfilExiste Or salida<>*obj\salidaGuardada))
  If clonar : salida=entrada : c2=c1 : EndIf
  If clonar
    If Not TD1_SsidValido(entrada) Or TD1_Clave(c1)="" Or (c1="" And (Not *obj\perfilExiste Or entrada<>*obj\entradaGuardada)) : error="Indica la red del router y su clave si no está guardada." : EndIf
  Else
    error=Configuracion_Error(entrada,salida,c1,c2,*obj\perfilExiste,*obj\entradaGuardada,*obj\salidaGuardada,copiarSalida)
  EndIf
  If error<>"" : Visualizacion_Avisar(*obj,error) : ProcedureReturn : EndIf

  args=TD1_HexTexto(entrada)+" "+TD1_Clave(c1)+" "+TD1_HexTexto(salida)+" "
  If clonar Or copiarSalida : args+"=" : Else : args+TD1_Clave(c2) : EndIf
  If Transporte_Enviar(*obj,"CONFIG_EDITAR",args)
    *obj\edicion=1 : *obj\edicionDesde=ElapsedMilliseconds() : *obj\entradaPedida=entrada : *obj\salidaPedida=salida
    SetGadgetText(#ClaveEntrada,"") : SetGadgetText(#ClaveSalida,"") : Visualizacion_Avisar(*obj,"Configuración enviada por el canal cifrado. Esperando prueba y relectura.")
  EndIf
EndProcedure
Procedure Visualizacion_Guardar(*obj.AplicacionEstado)
  If *obj\sesion\pendiente : ProcedureReturn : EndIf
  Protected ruta.s=SaveFileRequester("Guardar diagnóstico","TDongle_Diagnostico.txt","Texto|*.txt",0),f.i
  If ruta="" : ProcedureReturn : EndIf
  f=CreateFile(#PB_Any,ruta,#PB_UTF8)
  If f : WriteStringN(f,"T-Dongle "+#TD_VERSION+" · Último estado: "+*obj\ultimoEstado) : WriteStringN(f,"WiFi del PC: "+Enlace_Descripcion(@*obj\enlace,TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP"),TD1_ValorEstado(@*obj\indiceEstado,"BSSID_ORIGEN"),Bool(*obj\sesion\seguro\vinculada And ElapsedMilliseconds()-*obj\ultimaMuestra<6000),TD1_ValorEstado(@*obj\indiceEstado,"ORIGEN_SSID"))) : WriteStringN(f,"Ruta autenticada última: "+*obj\rutaObservada+" · TCP "+*obj\ipLocalSesion+" → "+*obj\destinoSesion) : WriteString(f,*obj\registro) : CloseFile(f) : Visualizacion_Avisar(*obj,"Diagnóstico guardado.") : Else : Visualizacion_Avisar(*obj,"No se pudo guardar.") : EndIf
EndProcedure

Procedure Visualizacion_Medidas(*obj.AplicacionEstado)
  Protected texto.s="Directa: "+Medida_Texto(@*obj\directa)+#CRLF$+"Repetida: "+Medida_Texto(@*obj\repetida)+#CRLF$
  Select Medida_Comparar(@*obj\directa,@*obj\repetida,ElapsedMilliseconds())
    Case 1 : texto+"Preferencia de estas muestras: directa. Sin cambio automático."
    Case 2 : texto+"Preferencia de estas muestras: repetida. Sin cambio automático."
    Case 3 : texto+"Sin ventaja concluyente según los márgenes definidos."
    Default : texto+"Faltan muestras comparables recientes (15 min, mismo destino/BSSID)."
  EndSelect
  If GetGadgetText(#MedidaInfo)<>texto : SetGadgetText(#MedidaInfo,texto) : EndIf
EndProcedure
Procedure Visualizacion_RegistrarMedida(*obj.AplicacionEstado)
  Protected m.MedidaEnlace,ap.s,origen.s
  If Not *obj\sesion\listo Or Not *obj\ultimaMuestra Or ElapsedMilliseconds()-*obj\ultimaMuestra>6000
    Visualizacion_Avisar(*obj,"Conecta al T-Dongle y espera un estado actual antes de registrar.") : ProcedureReturn
  EndIf
  ap=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_AP") : origen=TD1_ValorEstado(@*obj\indiceEstado,"BSSID_ORIGEN")
  Enlace_Consultar(@*obj\enlace)
  If *obj\enlace\error Or *obj\enlace\numero<>1 Or Len(ap)<>12 Or Len(origen)<>12 Or ap=origen Or (*obj\enlace\bssid<>ap And *obj\enlace\bssid<>origen)
    Visualizacion_Avisar(*obj,"No se puede identificar de forma inequívoca el AP de la prueba.") : ProcedureReturn
  EndIf
  m\destino=Trim(GetGadgetText(#MedidaDestino))
  If Len(m\destino)<1 Or Len(m\destino)>80 Or Not Medida_Numero(GetGadgetText(#MedidaBajada),@m\bajada,100000) Or Not Medida_Numero(GetGadgetText(#MedidaSubida),@m\subida,100000) Or Not Medida_Numero(GetGadgetText(#MedidaLatencia),@m\latencia,60000) Or Not Medida_Numero(GetGadgetText(#MedidaJitter),@m\jitter,60000) Or Not Medida_Numero(GetGadgetText(#MedidaPerdida),@m\perdida,100)
    Visualizacion_Avisar(*obj,"Indica destino y las cinco cifras medidas (coma o punto decimal).") : ProcedureReturn
  EndIf
  ; El boton registra una declaracion del operador; revalidar el BSSID.
  Protected anterior.s=*obj\enlace\bssid
  Enlace_Consultar(@*obj\enlace)
  If *obj\enlace\error Or *obj\enlace\numero<>1 Or *obj\enlace\bssid<>anterior Or ElapsedMilliseconds()-*obj\ultimaMuestra>6000
    Visualizacion_Avisar(*obj,"El enlace cambió o el estado caducó. No se registra.") : ProcedureReturn
  EndIf
  m\ap=ap : m\origen=origen : m\valida=1 : m\cuando=ElapsedMilliseconds()
  If anterior=ap
    CopyStructure(@m,@*obj\repetida,MedidaEnlace) : Estado_Registrar(*obj,"Ensayo externo declarado REPETIDA: "+Medida_Texto(@m)+" | "+m\destino)
  Else
    CopyStructure(@m,@*obj\directa,MedidaEnlace) : Estado_Registrar(*obj,"Ensayo externo declarado DIRECTA: "+Medida_Texto(@m)+" | "+m\destino)
  EndIf
  Visualizacion_Medidas(*obj)
EndProcedure

