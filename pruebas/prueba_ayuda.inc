Procedure VerificarAyuda(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
  PrintN("OK: "+mensaje)
EndProcedure
Procedure PulsarAyuda(*obj.AplicacionEstado,gadget.i)
  Protected e.i,i.i
  PostEvent(#PB_Event_Gadget,#Ventana,gadget)
  For i=1 To 300
    e=WaitWindowEvent(10)
    If e=#PB_Event_Gadget And EventGadget()=gadget : Aplicacion_Paso(*obj,e) : ProcedureReturn : EndIf
  Next
  VerificarAyuda(0,"evento no recibido")
EndProcedure
OpenConsole()
Define aplicacion.AplicacionEstado
Puerto_ConfigurarWifi(@aplicacion\sesion\puerto)
Visualizacion_Iniciar(@aplicacion)
VerificarAyuda(Bool(CountGadgetItems(#Pestanas)=6),"seis pestanas")
Interfaz_Pagina(@aplicacion,5)
VerificarAyuda(Bool(GetGadgetState(#Pestanas)=5),"ayuda accesible sin conexion")
VerificarAyuda(Bool(FindString(GetGadgetText(#AyudaVPNTexto),"SEGURIDAD:")>0),"advertencia de seguridad visible en el texto")
VerificarAyuda(Bool(GetGadgetText(#AyudaVPNLinea)=#VPN_WIREGUARD_IPV4),"linea de configuracion exacta")
PulsarAyuda(@aplicacion,#AyudaVPNCopiar)
VerificarAyuda(Bool(GetClipboardText()=#VPN_WIREGUARD_IPV4),"copiado de la linea completa")
ResizeWindow(#Ventana,#PB_Ignore,#PB_Ignore,760,500)
Interfaz_Redimensionar(@aplicacion)
VerificarAyuda(Bool(GadgetHeight(#AyudaVPNTexto)>=340 And GadgetWidth(#AyudaVPNTexto)>500),"redimensionado de ayuda")
PulsarAyuda(@aplicacion,#AyudaVPNVolver)
VerificarAyuda(Bool(GetGadgetState(#Pestanas)=0 And aplicacion\paginaUI=0),"volver a conexion")
VerificarAyuda(Bool(Not aplicacion\sesion\abierto And Not aplicacion\intento\hilo),"sin inicio de conexion por la ayuda")
End 0
