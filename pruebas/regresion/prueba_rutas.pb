EnableExplicit
#TD_PRUEBA_BUSQUEDA=1
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/ProtocoloTD1.pbi"
XIncludeFile "librerias/SeguridadCanal.pbi"
XIncludeFile "librerias/CanalTD1.pbi"
XIncludeFile "hardware/PuertoWifi.pbi"
XIncludeFile "hardware/DescubrimientoUDP.pbi"
XIncludeFile "librerias/SeleccionRutas.pbi"
Procedure Comprobar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
EndProcedure
OpenConsole()
Define plan.PlanRutas, busqueda.BusquedaUDP, servidor.i,cliente.i,escucha.i,modo.s=ProgramParameter(0),local.s
Comprobar(Puerto_SubredAP("192.168.73.2"),"subred limite inferior")
Comprobar(Puerto_SubredAP("192.168.73.254"),"subred limite superior")
Comprobar(Bool(Not Puerto_SubredAP("192.168.73.1")),"no es IP de cliente")
Comprobar(Bool(Not Puerto_SubredAP("192.168.73.255")),"broadcast")
Comprobar(Bool(Not Puerto_SubredAP("192.168.73.0")),"red")
Comprobar(Bool(Not Puerto_SubredAP("192.168.730.2")),"octeto invalido")
Comprobar(Bool(Not Puerto_SubredAP("192.168.50.23")),"LAN no es AP")
Ruta_Preparar(@plan,#True,#TD_IP_AP,"192.168.50.135",#TD_IP_AP)
Comprobar(Bool(Ruta_Siguiente(@plan)=#TD_IP_AP),"AP primero")
Comprobar(Bool(Ruta_Siguiente(@plan)="192.168.50.135"),"LAN alternativa")
Comprobar(Bool(Ruta_Siguiente(@plan)=""),"sin duplicados")
Ruta_Preparar(@plan,#False,#TD_IP_AP,"192.168.50.135",#TD_IP_AP)
Comprobar(Bool(Ruta_Siguiente(@plan)="192.168.50.135"),"LAN primero")
Comprobar(Bool(Ruta_Siguiente(@plan)=#TD_IP_AP),"AP alternativo")
Ruta_Preparar(@plan,#False,"","192.168.50.135","192.168.50.136",#True)
Comprobar(Bool(Ruta_Siguiente(@plan)="192.168.50.136"),"LAN ambigua: solo manual")
Comprobar(Bool(Ruta_Siguiente(@plan)=""),"no elegir LAN ambigua")
Comprobar(Bool(FindString(Ruta_Descripcion(0,"192.168.50.10",0),"LAN")=1),"ruta LAN aun sin BSSID")
Comprobar(Bool(FindString(Ruta_Descripcion(1,"192.168.73.2",1),"AP:")=1),"ruta AP autenticada")
Comprobar(Ruta_MigracionSegura(1000,11000,0,1,1,"LISTO","REPOSO"),"migracion estable y libre")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,10999,0,1,1,"LISTO","REPOSO")),"no migrar antes de 10s")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,1,1,1,"LISTO","REPOSO")),"no repetir migracion")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,0,1,"LISTO","REPOSO")),"no migrar sin reserva")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,1,0,"LISTO","REPOSO")),"no migrar con trabajo pendiente")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,1,1,"ESPERA_BOOT","REPOSO")),"no migrar con confirmacion HID")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,1,1,"ESCRIBIENDO","REPOSO")),"no migrar escribiendo HID")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,1,1,"LISTO","VISIBLE")),"no migrar con pantalla visible")
Comprobar(Bool(Not Ruta_MigracionSegura(1000,11000,0,1,1,"","REPOSO")),"no migrar con estado desconocido")
servidor=CreateNetworkServer(#PB_Any,0,#PB_Network_TCP|#PB_Network_IPv4,"127.0.0.1")
Comprobar(Bool(servidor<>0),"servidor local")
; Puerto_IPSocket consulta el socket nativo real, no un sustituto.
Define Dim dir.a(15)
Define lon.l=16
Comprobar(Bool(Puerto_GetSockName(ServerID(servidor),@dir(0),@lon)=0),"getsockname servidor")
Define puerto.i=(PeekU(@dir(2))>>8)|((PeekU(@dir(2))&255)<<8)
cliente=OpenNetworkConnection("127.0.0.1",puerto,#PB_Network_TCP|#PB_Network_IPv4,1000)
Comprobar(Bool(cliente<>0),"TCP local")
Comprobar(Bool(Puerto_IPSocket(ConnectionID(cliente))="127.0.0.1"),"IP local TCP real")
CloseNetworkConnection(cliente) : CloseNetworkServer(servidor)
PrintN("IP seleccionada por el SO hacia AP: "+Puerto_IPRutaAP())
Comprobar(Busqueda_Iniciar(@busqueda),"iniciar descubrimiento UDP")
Repeat : Delay(10) : Until Busqueda_Paso(@busqueda)
Comprobar(Bool(busqueda\ipAP=#TD_IP_AP),"conservar AP")
If modo="ambigua"
  Comprobar(Bool(busqueda\cantidadLAN=2 And busqueda\ipLAN="" And busqueda\ip=""),"LAN ambigua no elegida")
Else
  Comprobar(Bool(busqueda\cantidadLAN=1 And busqueda\ipLAN="192.168.50.135"),"conservar LAN aun tras AP")
  Comprobar(Bool(busqueda\ip="192.168.50.135"),"preferencia LAN segun ruta real")
EndIf
PrintN("OK: subredes, orden, deduplicacion, ruta autenticada, socket TCP y descubrimiento "+modo)
