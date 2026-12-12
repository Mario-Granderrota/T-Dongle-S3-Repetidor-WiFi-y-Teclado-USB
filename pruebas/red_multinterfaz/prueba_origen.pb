EnableExplicit
#TD_PRUEBA_IPHELPER=1
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/CanalTD1.pbi"
XIncludeFile "hardware/PuertoWifi.pbi"
Procedure Comprobar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
  PrintN("OK: "+mensaje)
EndProcedure
OpenConsole()
Define Dim redes.RedLocalIPv4(31)
Define n.i=Difusion_Redes(redes())
Comprobar(Bool(n=4),"se conservan dos IPv4 de la misma LAN, AP y /16; se excluyen tuneles, /31 y desconectados")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.50.135","192.168.50.132")="192.168.50.132"),"WiFi real seleccionada entre dos IP locales")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.50.135","10.77.0.10")=""),"ruta VPN y dos orígenes locales ambiguos: no adivinar")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.73.1","10.77.0.10")="192.168.73.2"),"AP directo prevalece sobre origen VPN")
Comprobar(Bool(Difusion_Origen(redes(),n,"172.16.12.45","")="172.16.0.2"),"máscara /16 real")
Comprobar(Bool(Difusion_Origen(redes(),n,"10.77.0.1","10.77.0.10")=""),"no usar WireGuard")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.50.255","192.168.50.132")=""),"no conectar TCP a broadcast")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.50.0","192.168.50.132")=""),"no conectar TCP a dirección de red")
Comprobar(Bool(Difusion_Origen(redes(),n,"192.168.50.135","192.168.50.134")="192.168.50.134"),"alternativa LAN elegida por SO")
; Desambiguación por prefijo más específico, independientemente del orden.
redes(4)\ip=Puerto_IPNumero("192.168.50.130") : redes(4)\mascara=Puerto_IPNumero("255.255.255.128") : redes(4)\destino=Puerto_IPNumero("192.168.50.255")
Comprobar(Bool(Difusion_Origen(redes(),5,"192.168.50.135","192.168.50.132")="192.168.50.130"),"subred /25 gana frente a /24")
