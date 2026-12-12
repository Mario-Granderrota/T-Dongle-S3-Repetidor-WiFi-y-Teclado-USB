CompilerIf #PB_Compiler_OS<>#PB_OS_Windows
  ImportC ""
    Puerto_OpcionSocket.i(fd.i,nivel.l,opcion.l,*valor,longitud.l) As "setsockopt"
    Puerto_Socket.i(familia.l,tipo.l,protocolo.l) As "socket"
    Puerto_Connect.l(fd.i,*direccion,longitud.l) As "connect"
    Puerto_GetSockName.l(fd.i,*direccion,*longitud) As "getsockname"
    Puerto_Close.l(fd.i) As "close"
  EndImport
CompilerEndIf
Procedure Puerto_SinDemora(conexion.i)
  Protected uno.l=1
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    setsockopt_(ConnectionID(conexion),6,1,@uno,4)
  CompilerElse
    Puerto_OpcionSocket(ConnectionID(conexion),6,1,@uno,4)
  CompilerEndIf
EndProcedure
; Adaptador de transporte TCP (permisos en la aplicacion). Sin cambios de red de Windows.
Procedure.b Puerto_DireccionValida(nombre.s)
  nombre=Trim(nombre)
  ; Solo IPv4 literal de una red privada; no resolver nombres ni enviar a Internet.
  Protected i.i,octeto.s,valor.i,primero.i,segundo.i
  If CountString(nombre,".")<>3 : ProcedureReturn #False : EndIf
  For i=1 To 4
    octeto=StringField(nombre,i,".") : valor=Val(octeto)
    If octeto<>Str(valor) Or valor<0 Or valor>255 : ProcedureReturn #False : EndIf
    If i=1 : primero=valor : ElseIf i=2 : segundo=valor : EndIf
  Next
  If Not (primero=10 Or (primero=172 And segundo>=16 And segundo<=31) Or (primero=192 And segundo=168) Or (primero=169 And segundo=254) Or (primero=100 And segundo>=64 And segundo<=127)) : ProcedureReturn #False : EndIf
  ProcedureReturn #True
EndProcedure
#TD_IP_AP = "192.168.73.1"
Procedure.b Puerto_SubredAP(ip.s)
  ProcedureReturn Bool(Puerto_DireccionValida(ip) And Left(ip,11)="192.168.73." And Val(StringField(ip,4,"."))>=2 And Val(StringField(ip,4,"."))<=254)
EndProcedure
Procedure.s Puerto_IPSocket(fd.i)
  Protected Dim direccion.a(15)
  Protected longitud.l=16,ret.l
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    ret=getsockname_(fd,@direccion(0),@longitud)
  CompilerElse
    ret=Puerto_GetSockName(fd,@direccion(0),@longitud)
  CompilerEndIf
  If ret<>0 Or longitud<16 Or PeekU(@direccion(0))<>2 : ProcedureReturn "" : EndIf
  ProcedureReturn IPString(PeekL(@direccion(4)))
EndProcedure
Procedure.l Puerto_IPNumero(ip.s)
  ProcedureReturn MakeIPAddress(Val(StringField(ip,1,".")),Val(StringField(ip,2,".")),Val(StringField(ip,3,".")),Val(StringField(ip,4,".")))
EndProcedure
Procedure.s Puerto_IPRuta(destino.s)
  Protected fd.i,ret.l,ip.s
  Protected Dim direccion.a(15)
  PokeW(@direccion(0),2) : PokeW(@direccion(2),(41730>>8)|((41730&255)<<8))
  If Not Puerto_DireccionValida(destino) : ProcedureReturn "" : EndIf
  PokeL(@direccion(4),Puerto_IPNumero(destino))
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    fd=socket_(2,2,17)
    If fd=-1 : ProcedureReturn "" : EndIf
    ret=connect_(fd,@direccion(0),16)
    If ret=0 : ip=Puerto_IPSocket(fd) : EndIf
    closesocket_(fd)
  CompilerElse
    fd=Puerto_Socket(2,2,17)
    If fd<0 : ProcedureReturn "" : EndIf
    ret=Puerto_Connect(fd,@direccion(0),16)
    If ret=0 : ip=Puerto_IPSocket(fd) : EndIf
    Puerto_Close(fd)
  CompilerEndIf
  ProcedureReturn ip
EndProcedure
XIncludeFile "DifusionLocalWindows.pbi"
Procedure.s Puerto_OrigenLocal(destino.s)
  Protected ruta.s=Puerto_IPRuta(destino)
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_IPHELPER,#PB_Constant)
    Protected Dim redes.RedLocalIPv4(31)
    Protected cantidad.i=Difusion_Redes(redes())
    ProcedureReturn Difusion_Origen(redes(),cantidad,destino,ruta)
  CompilerElse
    ProcedureReturn ruta
  CompilerEndIf
EndProcedure
Procedure.s Puerto_IPRutaAP()
  ProcedureReturn Puerto_OrigenLocal(#TD_IP_AP)
EndProcedure
Procedure.b Puerto_WifiAbrir(*obj.CanalTD1,nombre.s)
  nombre=Trim(nombre)
  If *obj\abierto : ProcedureReturn #False : EndIf
  *obj\error="Dirección IPv4 no admitida: usa la IP local mostrada en la TFT."
  If Not Puerto_DireccionValida(nombre) : ProcedureReturn #False : EndIf
  *obj\error="No se ha podido abrir TCP."
  Protected origen.s=Puerto_OrigenLocal(nombre)
  If origen="" : *obj\error="No hay IPv4 física local compatible con el destino." : ProcedureReturn #False : EndIf
  *obj\identificador=OpenNetworkConnection(nombre,#TD_PUERTO_MONITOR,#PB_Network_TCP|#PB_Network_IPv4,5000,origen)
  If Not *obj\identificador : ProcedureReturn #False : EndIf
  Puerto_SinDemora(*obj\identificador)
  *obj\error="" : *obj\abierto=1 : *obj\posicion=0 : *obj\cantidad=0
  ProcedureReturn #True
EndProcedure
Procedure Puerto_WifiCerrar(*obj.CanalTD1)
  If *obj\abierto : CloseNetworkConnection(*obj\identificador) : EndIf
  *obj\abierto=0 : *obj\identificador=0 : *obj\posicion=0 : *obj\cantidad=0
  FillMemory(@*obj\rx[0],2048,0)
EndProcedure
Procedure.i Puerto_WifiDisponible(*obj.CanalTD1)
  Protected resultado.i
  If Not *obj\abierto : ProcedureReturn 0 : EndIf
  If *obj\posicion<*obj\cantidad : ProcedureReturn *obj\cantidad-*obj\posicion : EndIf
  Select NetworkClientEvent(*obj\identificador)
    Case #PB_NetworkEvent_Data
      resultado=ReceiveNetworkData(*obj\identificador,@*obj\rx[0],2048)
      If resultado>0 : *obj\posicion=0 : *obj\cantidad=resultado : ProcedureReturn resultado : EndIf
      If resultado<0 : Puerto_WifiCerrar(*obj) : EndIf
    Case #PB_NetworkEvent_Disconnect
      Puerto_WifiCerrar(*obj)
  EndSelect
  ProcedureReturn 0
EndProcedure
Procedure.i Puerto_WifiLeer(*obj.CanalTD1,*datos,n.i)
  Protected cantidad.i
  If Not *obj\abierto Or n<=0 : ProcedureReturn 0 : EndIf
  cantidad=n : If cantidad>*obj\cantidad-*obj\posicion : cantidad=*obj\cantidad-*obj\posicion : EndIf
  If cantidad<=0 : ProcedureReturn 0 : EndIf
  CopyMemory(@*obj\rx[*obj\posicion],*datos,cantidad) : *obj\posicion+cantidad
  ProcedureReturn cantidad
EndProcedure
Procedure.i Puerto_WifiEscribir(*obj.CanalTD1,*datos,n.i)
  If *obj\abierto : ProcedureReturn SendNetworkData(*obj\identificador,*datos,n) : EndIf
  ProcedureReturn 0
EndProcedure
Procedure Puerto_ConfigurarWifi(*obj.CanalTD1)
  *obj\red=1
  *obj\abrir=@Puerto_WifiAbrir() : *obj\cerrar=@Puerto_WifiCerrar() : *obj\disponible=@Puerto_WifiDisponible()
  *obj\leer=@Puerto_WifiLeer() : *obj\escribir=@Puerto_WifiEscribir()
EndProcedure
; La conexion se abre fuera del hilo de la interfaz. Solo se transfiere el
; identificador terminado; todos los envios/lecturas siguen en el hilo principal.
Structure IntentoWifi
  hilo.i
  mutex.i
  terminado.b
  anulado.b
  conexion.i
  direccion.s
  origen.s
  origenManual.s
  detalle.s
EndStructure
Procedure Puerto_ConectarHilo(*obj.IntentoWifi)
  Protected conexion.i,origen.s=*obj\origenManual,ruta.s=Puerto_IPRuta(*obj\direccion),detalle.s
  If origen="" : origen=Puerto_OrigenLocal(*obj\direccion) : EndIf
  If origen<>""
    conexion=OpenNetworkConnection(*obj\direccion,#TD_PUERTO_MONITOR,#PB_Network_TCP|#PB_Network_IPv4,3000,origen)
    detalle="Origen TCP solicitado: "+origen+"; ruta SO: "+ruta+"; destino: "+*obj\direccion+"."
    If *obj\origenManual<>"" : detalle+" Origen manual." : EndIf
    If conexion
      If Puerto_IPSocket(ConnectionID(conexion))<>origen
        CloseNetworkConnection(conexion) : conexion=0 : detalle+" Origen real inesperado; conexión cerrada."
      EndIf
    EndIf
  Else
    detalle="Sin interfaz física en la subred de "+*obj\direccion+"; ruta SO: "+ruta+". No se envía por el túnel."
  EndIf
  LockMutex(*obj\mutex)
  If *obj\anulado And conexion : CloseNetworkConnection(conexion) : conexion=0 : EndIf
  *obj\origen=origen : *obj\detalle=detalle : *obj\conexion=conexion : *obj\terminado=1 : UnlockMutex(*obj\mutex)
EndProcedure
Procedure.b Puerto_Intentar(*obj.IntentoWifi,direccion.s,origenManual.s="")
  If *obj\hilo Or Not Puerto_DireccionValida(direccion) : ProcedureReturn #False : EndIf
  If origenManual<>"" And Not Puerto_DireccionValida(origenManual) : ProcedureReturn #False : EndIf
  *obj\direccion=direccion : *obj\origenManual=origenManual : *obj\origen="" : *obj\detalle="" : *obj\terminado=0 : *obj\anulado=0 : *obj\conexion=0 : *obj\mutex=CreateMutex()
  If Not *obj\mutex : ProcedureReturn #False : EndIf
  *obj\hilo=CreateThread(@Puerto_ConectarHilo(),*obj)
  If Not *obj\hilo : FreeMutex(*obj\mutex) : *obj\mutex=0 : ProcedureReturn #False : EndIf
  ProcedureReturn #True
EndProcedure
Procedure Puerto_AnularIntento(*obj.IntentoWifi)
  If *obj\mutex : LockMutex(*obj\mutex) : *obj\anulado=1 : UnlockMutex(*obj\mutex) : EndIf
EndProcedure
Procedure.i Puerto_RecogerIntento(*obj.IntentoWifi,*conexion.Integer)
  Protected terminado.b,anulado.b,resultado.i
  If Not *obj\hilo : ProcedureReturn -1 : EndIf
  LockMutex(*obj\mutex) : terminado=*obj\terminado : anulado=*obj\anulado : resultado=*obj\conexion
  If terminado : *obj\conexion=0 : EndIf
  UnlockMutex(*obj\mutex)
  If Not terminado : ProcedureReturn 0 : EndIf
  WaitThread(*obj\hilo) : FreeMutex(*obj\mutex) : *obj\hilo=0 : *obj\mutex=0
  If anulado And resultado : CloseNetworkConnection(resultado) : resultado=0 : EndIf
  *conexion\i=resultado : ProcedureReturn 1+Bool(resultado<>0)
EndProcedure
Procedure Puerto_FinalizarIntento(*obj.IntentoWifi)
  Protected conexion.i
  Puerto_AnularIntento(*obj)
  If *obj\hilo : WaitThread(*obj\hilo) : Puerto_RecogerIntento(*obj,@conexion) : EndIf
EndProcedure
