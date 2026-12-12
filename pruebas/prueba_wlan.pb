EnableExplicit
#TD_PRUEBA_WLAN=1
XIncludeFile "hardware/EnlaceWifiWindows.pbi"
Procedure Verificar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
EndProcedure
OpenConsole()
Define obj.EnlacePC
Enlace_Consultar(@obj)
Verificar(Bool(obj\numero=1 And obj\error=0 And obj\ssidHex="54455354" And obj\bssid="020000000001" And obj\perfil="Perfil compartido"),"atributos")
Verificar(Bool(Enlace_SolicitarAP(@obj,"020000000002","54455354")=0),"solicitud aceptada")
Verificar(Bool(Enlace_SolicitarAP(@obj,"020000000002","99999999")=-10),"SSID distinto")
Verificar(Bool(Enlace_SolicitarAP(@obj,"FFFFFFFFFFFF","54455354")=-10),"MAC inválida")
Verificar(Bool(Enlace_SolicitarAP(@obj,"020000000001","54455354")=-11),"ya asociado")
obj\error=5 : Verificar(Bool(Enlace_SolicitarAP(@obj,"020000000002","54455354")=5),"permiso denegado")
obj\error=0 : obj\numero=2 : Verificar(Bool(Enlace_SolicitarAP(@obj,"020000000002","54455354")=-10),"varios adaptadores")
PrintN("OK: atributos, llamada ABI x64, rechazo de casos ambiguos y permiso denegado.")
End 0
