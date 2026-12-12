; Se concatena a las inclusiones reales de TDongle.pb para ejecutar la GUI,
; los procedimientos de Aplicacion, Sesion y criptografia de produccion.
Global respuestaDoble.s, posDoble.i=1, enviosDoble.i
Procedure VerificarBrillo(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
EndProcedure
Procedure.i DobleEscribir(*obj.CanalTD1,*datos,n.i)
  enviosDoble+1 : ProcedureReturn n
EndProcedure
Procedure.i DobleDisponible(*obj.CanalTD1)
  ProcedureReturn Len(respuestaDoble)-posDoble+1
EndProcedure
Procedure.i DobleLeer(*obj.CanalTD1,*datos,n.i)
  If n<>1 Or posDoble>Len(respuestaDoble) : ProcedureReturn 0 : EndIf
  PokeA(*datos,Asc(Mid(respuestaDoble,posDoble,1))) : posDoble+1 : ProcedureReturn 1
EndProcedure
Procedure DobleCerrar(*obj.CanalTD1)
  *obj\abierto=0
EndProcedure
Procedure.s EstadoDoble(pedido.i,pwm.i,etapa.i=0)
  Protected i.i,k.s,v.s,s.s
  For i=1 To #TD_CAMPOS_ESTADO
    k=TD_CampoEstado(i) : v="1"
    Select k
      Case "BRILLO_MAX" : v=Str(pedido)
      Case "BRILLO" : v=Str(pwm)
      Case "ETAPA" : v=Str(etapa)
      Case "USB_PERFIL" : v="HID"
      Case "TFT_REMOTA" : v="REPOSO"
      Case "HID_ESTADO","HID_REMOTO" : v="LISTO"
      Case "AP_IP" : v=#TD_IP_AP
      Case "IP" : v="192.168.50.135"
      Case "PARADA","CAMBIO_MS","RADIO_OFF","TFT_BYTES" : v="0"
      Case "BSSID_AP","BSSID_ORIGEN" : v="001122334455"
      Case "AP_SSID","ORIGEN_SSID" : v="54657374"
      Case "LED_RGB" : v="010203"
    EndSelect
    If i>1 : s+" " : EndIf
    s+k+"="+v
  Next
  ProcedureReturn s
EndProcedure
Procedure ResponderDoble(*obj.AplicacionEstado,resultado.s,cuerpo.s)
  Protected plano.s="TD1 "+Str(*obj\sesion\pendiente)+" "+resultado+" "+cuerpo,n.i=Len(plano),p.i=16-n%16,i.i,iv.s,cifrado.s,firma.s
  Dim datos.a(1311) : Dim salida.a(1311) : Dim vector.a(15)
  PokeS(@datos(0),plano,-1,#PB_Ascii|#PB_String_NoZero) : FillMemory(@datos(n),p,p)
  For i=0 To 15 : vector(i)=i : Next
  VerificarBrillo(AESEncoder(@datos(0),@salida(0),n+p,@*obj\sesion\seguro\aes[0],256,@vector(0),#PB_Cipher_CBC),"AES respuesta")
  iv=Seguro_Hex(@vector(0),16) : cifrado=Seguro_Hex(@salida(0),n+p)
  firma=Seguro_Hmac(*obj\sesion\seguro\mac,"TD8:S:"+*obj\sesion\seguro\nonce+":"+*obj\sesion\seguro\cliente+":"+Str(*obj\sesion\pendiente)+":"+Str(*obj\sesion\seguro\contador)+":"+iv+":"+cifrado)
  respuestaDoble="TD1 "+Str(*obj\sesion\pendiente)+" OK CIFRADO "+Str(*obj\sesion\seguro\contador)+" "+iv+" "+cifrado+" "+firma+#LF$
  posDoble=1
EndProcedure
Procedure EventoDoble(*obj.AplicacionEstado,gadget.i,tipo.i=0)
  Protected e.i,i.i
  PostEvent(#PB_Event_Gadget,#Ventana,gadget,tipo)
  For i=1 To 300
    e=WaitWindowEvent(10)
    If e=#PB_Event_Gadget And EventGadget()=gadget : Aplicacion_Paso(*obj,e) : ProcedureReturn : EndIf
  Next
  VerificarBrillo(0,"evento no recibido")
EndProcedure
OpenConsole()
Define obj.AplicacionEstado,s.s,i.i,envios.i
Visualizacion_Iniciar(@obj)
Delay(20)
obj\sesion\abierto=1 : obj\sesion\listo=1 : obj\sesion\perfilLeido=1 : obj\sesion\puerto\abierto=1
obj\sesion\puerto\escribir=@DobleEscribir() : obj\sesion\puerto\disponible=@DobleDisponible() : obj\sesion\puerto\leer=@DobleLeer() : obj\sesion\puerto\cerrar=@DobleCerrar()
VerificarBrillo(Seguro_Preparar(@obj\sesion\seguro,"ABCDEFGHJK","0123456789ABCDEF0123456789ABCDEF"),"preparar")
VerificarBrillo(Seguro_Aceptar(@obj\sesion\seguro,Seguro_Hmac(obj\sesion\seguro\maestra,"TD8-OK:"+obj\sesion\seguro\nonce+":"+obj\sesion\seguro\cliente)),"autenticar")
VerificarBrillo(Bool(CountGadgetItems(#Brillo)=9),"nueve escalones GUI")
For i=0 To 8
  VerificarBrillo(Bool(GetGadgetItemData(#Brillo,i)=Val(StringField("13 26 38 51 64 102 153 204 255",i+1," "))),"datos selector")
Next
VerificarBrillo(Transporte_Enviar(@obj,"ESTADO"),"sondeo inicial")
ResponderDoble(@obj,"OK",EstadoDoble(64,64))
While DobleDisponible(@obj\sesion\puerto)>0 : Transporte_Atender(@obj) : Wend
VerificarBrillo(Bool(GetGadgetState(#Brillo)=4 And obj\ultimaMuestra>0),"selector sincronizado")
Visualizacion_ActualizarControles(@obj)
; Iniciar un sondeo real. Aplicar queda disponible, la orden debe esperar.
VerificarBrillo(Transporte_Enviar(@obj,"ESTADO"),"sondeo concurrente")
VerificarBrillo(Visualizacion_BrilloDisponible(@obj),"sondeo no bloquea la peticion")
SetGadgetState(#Brillo,5) : EventoDoble(@obj,#Brillo,#PB_EventType_Change)
VerificarBrillo(obj\brilloEditado,"edicion preservada")
EventoDoble(@obj,#AplicarBrillo)
VerificarBrillo(Bool(obj\brilloFase=1 And obj\ordenPendiente="BRILLO" And obj\argumentosPendientes="102"),"click durante sondeo en cola")
ResponderDoble(@obj,"OK",EstadoDoble(64,64))
While DobleDisponible(@obj\sesion\puerto)>0 : Aplicacion_Paso(@obj,0) : Wend
VerificarBrillo(Bool(obj\ordenPendiente="" And obj\sesion\verboPendiente="BRILLO" And obj\brilloFase=1 And GetGadgetState(#Brillo)=5),"envio tras sondeo sin perder edicion")
ResponderDoble(@obj,"OK","SOLICITADO")
Transporte_Atender(@obj)
VerificarBrillo(Bool(obj\brilloFase=2 And Not obj\sesion\pendiente And Not Visualizacion_BrilloDisponible(@obj)),"acuse no es lectura")
obj\sesion\siguiente=0 : Aplicacion_Paso(@obj,0)
VerificarBrillo(Bool(obj\sesion\verboPendiente="ESTADO" And obj\sesion\pendiente),"relectura")
ResponderDoble(@obj,"OK",EstadoDoble(102,24,3))
While DobleDisponible(@obj\sesion\puerto)>0 : Transporte_Atender(@obj) : Wend
VerificarBrillo(Bool(obj\brilloFase=0 And GetGadgetState(#Brillo)=5 And FindString(GetGadgetText(#AvisoGlobal),"PWM 9 %")),"pedido confirmado y PWM limitado")
; Cambio local, sin edicion pendiente: actualizar selector.
VerificarBrillo(Transporte_Enviar(@obj,"ESTADO"),"sondeo cambio local")
ResponderDoble(@obj,"OK",EstadoDoble(26,26))
While DobleDisponible(@obj\sesion\puerto)>0 : Transporte_Atender(@obj) : Wend
VerificarBrillo(Bool(GetGadgetState(#Brillo)=1),"cambio local sincronizado")
; Rechazo autentico del firmware: desbloquear, no reenviar.
SetGadgetState(#Brillo,8) : EventoDoble(@obj,#Brillo,#PB_EventType_Change) : EventoDoble(@obj,#AplicarBrillo)
VerificarBrillo(Bool(obj\sesion\verboPendiente="BRILLO" And obj\brilloFase=1),"segundo envio")
ResponderDoble(@obj,"ERR","PROTECCION_ENCLAVADA") : Transporte_Atender(@obj)
VerificarBrillo(Bool(obj\brilloFase=0 And FindString(GetGadgetText(#AvisoGlobal),"PROTECCION_ENCLAVADA")),"rechazo visible")
; Cancelacion de una orden que estaba en cola por cierre del transporte.
VerificarBrillo(Transporte_Enviar(@obj,"ESTADO"),"sondeo final")
SetGadgetState(#Brillo,7) : EventoDoble(@obj,#Brillo,#PB_EventType_Change) : EventoDoble(@obj,#AplicarBrillo)
VerificarBrillo(Bool(obj\ordenPendiente="BRILLO"),"orden en cola antes de cierre")
envios=enviosDoble : Transporte_Cerrar(@obj) : Aplicacion_Paso(@obj,0)
VerificarBrillo(Bool(obj\brilloFase=0 And obj\ordenPendiente="" And enviosDoble=envios),"cierre sin reenvio")
PrintN("OK GUI PureBasic real + AES/HMAC: 9 niveles, lectura inicial, clic durante ESTADO, cola, acuse, relectura limitada, cambio local, rechazo y cierre sin reenvio.")
End 0
