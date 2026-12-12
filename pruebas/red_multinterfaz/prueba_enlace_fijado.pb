EnableExplicit
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/ProtocoloTD1.pbi"
XIncludeFile "librerias/SeguridadCanal.pbi"
XIncludeFile "librerias/CanalTD1.pbi"
XIncludeFile "hardware/PuertoWifi.pbi"
XIncludeFile "hardware/DescubrimientoUDP.pbi"
Procedure Comprobar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
  PrintN("OK: "+mensaje)
EndProcedure
OpenConsole()
Define intento.IntentoWifi,conexion.i,r.i,ip.s=ProgramParameter(0),busqueda.BusquedaUDP,uno.i,dos.i
Comprobar(Puerto_Intentar(@intento,ip,ip),"iniciar TCP en hilo con origen explícito")
Repeat : Delay(5) : r=Puerto_RecogerIntento(@intento,@conexion) : Until r<>0
Comprobar(Bool(r=2 And conexion<>0),"TCP local enlazado")
Comprobar(Bool(Puerto_IPSocket(ConnectionID(conexion))=ip),"origen real coincide con origen explícito")
CloseNetworkConnection(conexion)
Comprobar(Puerto_Intentar(@intento,ip,"10.255.255.254"),"intento con IP inexistente")
Repeat : Delay(5) : r=Puerto_RecogerIntento(@intento,@conexion) : Until r<>0
Comprobar(Bool(r=1 And conexion=0),"origen no disponible: no hay fallback silencioso")
Comprobar(Bool(Not Puerto_Intentar(@intento,ip,"invalida")),"rechazar origen inválido")
busqueda\nonce="0123456789ABCDEF0123456789ABCDEF"
uno=Busqueda_Abrir(@busqueda,"127.0.0.1") : dos=Busqueda_Abrir(@busqueda,"127.0.0.3")
Comprobar(Bool(uno<>0 And dos<>0 And uno<>dos And busqueda\numeroSockets=2),"dos sockets UDP ligados por separado")
Comprobar(Bool(Busqueda_Enviar(@busqueda,uno,MakeIPAddress(127,0,0,2))=43),"UDP desde primera IP")
Comprobar(Bool(Busqueda_Enviar(@busqueda,dos,MakeIPAddress(127,0,0,2))=43),"UDP desde segunda IP")
busqueda\desde=ElapsedMilliseconds()
Repeat : Delay(10) : Until Busqueda_Paso(@busqueda)
Comprobar(Bool(busqueda\cantidadLAN=2 And busqueda\ipLAN=""),"recibir ambas respuestas sin escoger una LAN ambigua")
Comprobar(Bool(busqueda\numeroSockets=0 And busqueda\conexion=0),"cerrar todos los sockets")
