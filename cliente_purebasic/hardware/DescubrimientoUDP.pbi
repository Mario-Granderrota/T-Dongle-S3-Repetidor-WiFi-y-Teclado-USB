CompilerIf #PB_Compiler_OS<>#PB_OS_Windows
  ImportC ""
    Busqueda_Setsockopt.i(fd.i,nivel.l,opcion.l,*valor,longitud.l) As "setsockopt"
    Busqueda_Sendto.i(fd.i,*datos,n.i,flags.l,*destino,longitud.l) As "sendto"
  EndImport
CompilerEndIf
Structure BusquedaUDP
  conexion.i
  sockets.i[32]
  numeroSockets.i
  desde.q
  nonce.s
  cantidad.i
  ip.s
  error.s
  detalle.s
  ipAP.s
  ipLAN.s
  cantidadLAN.i
  encontradas.s[8]
EndStructure
Procedure Busqueda_Cerrar(*obj.BusquedaUDP)
  Protected i.i
  For i=0 To *obj\numeroSockets-1
    CloseNetworkServer(*obj\sockets[i]) : *obj\sockets[i]=0
  Next
  *obj\numeroSockets=0 : *obj\conexion=0
EndProcedure
Procedure.i Busqueda_Enviar(*obj.BusquedaUDP,servidor.i,ip.l)
  Protected Dim direccion.a(15)
  Protected Dim datos.a(63)
  Protected texto.s="TD8 BUSCAR "+*obj\nonce
  PokeW(@direccion(0),2) : PokeW(@direccion(2),(41730>>8)|((41730&255)<<8)) : PokeL(@direccion(4),ip)
  PokeS(@datos(0),texto,-1,#PB_Ascii|#PB_String_NoZero)
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    ProcedureReturn sendto_(ServerID(servidor),@datos(0),43,0,@direccion(0),16)
  CompilerElse
    ProcedureReturn Busqueda_Sendto(ServerID(servidor),@datos(0),43,0,@direccion(0),16)
  CompilerEndIf
EndProcedure
Procedure.i Busqueda_Abrir(*obj.BusquedaUDP,origen.s)
  Protected servidor.i,uno.l=1,ret.i
  If *obj\numeroSockets>=32 : ProcedureReturn 0 : EndIf
  servidor=CreateNetworkServer(#PB_Any,0,#PB_Network_UDP|#PB_Network_IPv4,origen)
  If Not servidor : ProcedureReturn 0 : EndIf
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    ret=setsockopt_(ServerID(servidor),$FFFF,$20,@uno,4)
  CompilerElse
    ret=Busqueda_Setsockopt(ServerID(servidor),1,6,@uno,4)
  CompilerEndIf
  If ret<>0 : CloseNetworkServer(servidor) : ProcedureReturn 0 : EndIf
  *obj\sockets[*obj\numeroSockets]=servidor : *obj\numeroSockets+1 : *obj\conexion=servidor
  ProcedureReturn servidor
EndProcedure
Procedure.b Busqueda_Iniciar(*obj.BusquedaUDP,conocida.s="")
  Protected Dim azar.a(15)
  Protected envios.i,i.i,servidor.i,local.s,objetivo.l
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_IPHELPER,#PB_Constant)
    Protected Dim redes.RedLocalIPv4(31)
    Protected cantidad.i
  CompilerEndIf
  Busqueda_Cerrar(*obj) : *obj\cantidad=0 : *obj\ip="" : *obj\error="" : *obj\ipAP="" : *obj\ipLAN="" : *obj\cantidadLAN=0 : *obj\detalle=""
  For i=0 To 7 : *obj\encontradas[i]="" : Next
  If Not OpenCryptRandom() : ProcedureReturn #False : EndIf
  If Not CryptRandomData(@azar(0),16) : CloseCryptRandom() : ProcedureReturn #False : EndIf
  CloseCryptRandom() : *obj\nonce=Seguro_Hex(@azar(0),16)
  CompilerIf Defined(TD_PRUEBA_BUSQUEDA,#PB_Constant)
    servidor=Busqueda_Abrir(*obj,"127.0.0.1")
    If servidor : envios=Bool(Busqueda_Enviar(*obj,servidor,MakeIPAddress(127,0,0,2))=43) : EndIf
  CompilerElse
    CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_IPHELPER,#PB_Constant)
      cantidad=Difusion_Redes(redes())
      For i=0 To cantidad-1
        local=IPString(redes(i)\ip) : servidor=Busqueda_Abrir(*obj,local)
        If Not servidor : *obj\detalle+" Fallo bind "+local+"." : Continue : EndIf
        If Busqueda_Enviar(*obj,servidor,redes(i)\destino)=43
          envios+1 : *obj\detalle+" "+local+" → "+IPString(redes(i)\destino)+"."
        Else
          *obj\detalle+" Fallo difusión desde "+local+"."
        EndIf
        If Puerto_SubredAP(local)
          envios+Bool(Busqueda_Enviar(*obj,servidor,Puerto_IPNumero(#TD_IP_AP))=43)
        EndIf
        If Puerto_DireccionValida(conocida) And conocida<>#TD_IP_AP
          objetivo=Puerto_IPNumero(conocida)
          If (objetivo & redes(i)\mascara)=(redes(i)\ip & redes(i)\mascara)
            envios+Bool(Busqueda_Enviar(*obj,servidor,objetivo)=43)
          EndIf
        EndIf
      Next
      *obj\detalle="UDP local (origen fijado):"+*obj\detalle
    CompilerElse
      servidor=Busqueda_Abrir(*obj,"")
      If servidor
        envios=Bool(Busqueda_Enviar(*obj,servidor,-1)=43)
        If Puerto_SubredAP(Puerto_IPRutaAP()) : envios+Bool(Busqueda_Enviar(*obj,servidor,Puerto_IPNumero(#TD_IP_AP))=43) : EndIf
        If Puerto_DireccionValida(conocida) And conocida<>#TD_IP_AP : envios+Bool(Busqueda_Enviar(*obj,servidor,Puerto_IPNumero(conocida))=43) : EndIf
      EndIf
    CompilerEndIf
  CompilerEndIf
  If Not envios : *obj\error="Sin envíos UDP locales. Utiliza la IP de la TFT directamente." : Busqueda_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\desde=ElapsedMilliseconds() : ProcedureReturn #True
EndProcedure
Procedure.b Busqueda_Paso(*obj.BusquedaUDP)
  Protected Dim datos.a(511)
  Protected n.i,texto.s,ip.s,i.i,j.i,k.i,existe.b
  If Not *obj\conexion : ProcedureReturn #False : EndIf
  For k=0 To *obj\numeroSockets-1
  For j=1 To 8
    If NetworkServerEvent(*obj\sockets[k])<>#PB_NetworkEvent_Data : Break : EndIf
    n=ReceiveNetworkData(EventClient(),@datos(0),512)
    If n>0
      texto=PeekS(@datos(0),n,#PB_Ascii)
      If Left(texto,9)="TD8 AQUI " And StringField(texto,3," ")=*obj\nonce And TD1_Campo(texto,"TCP")="41731"
        If TD1_Campo(texto,"FW")<>#TD_VERSION : *obj\error="Hay otro firmware: "+TD1_Campo(texto,"FW")+". Usa firmware y cliente de la misma versión." : Continue : EndIf
        ip=TD1_Campo(texto,"IP")
        If Not Puerto_DireccionValida(ip) : Continue : EndIf
        If ip=#TD_IP_AP : *obj\ipAP=ip : Continue : EndIf
        existe=0 : For i=0 To 7 : If *obj\encontradas[i]=ip : existe=1 : Break : EndIf : Next
        If Not existe And *obj\cantidadLAN<9
          If *obj\cantidadLAN<8 : *obj\encontradas[*obj\cantidadLAN]=ip : EndIf
          *obj\cantidadLAN+1
          If *obj\cantidadLAN=1 : *obj\ipLAN=ip : Else : *obj\ipLAN="" : EndIf
        EndIf
      EndIf
    EndIf
  Next
  Next
  If ElapsedMilliseconds()-*obj\desde>=1800
    *obj\cantidad=*obj\cantidadLAN+Bool(*obj\ipAP<>"")
    ; No perder la alternativa LAN al descubrir el AP. La ruta local
    ; del sistema operativo es solo un indicio, no prueba de BSSID.
    If *obj\ipAP<>"" And Puerto_SubredAP(Puerto_IPRutaAP())
      *obj\ip=*obj\ipAP
    ElseIf *obj\cantidadLAN=1
      *obj\ip=*obj\ipLAN
    ElseIf *obj\cantidadLAN=0
      *obj\ip=*obj\ipAP
    EndIf
    Busqueda_Cerrar(*obj) : ProcedureReturn #True
  EndIf
  ProcedureReturn #False
EndProcedure
