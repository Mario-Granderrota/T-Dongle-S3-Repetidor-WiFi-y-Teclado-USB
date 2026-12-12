; IP Helper: calcular la difusion IPv4 de las interfaces LAN activas.
; No depende de permisos WLAN ni modifica las rutas del sistema.
Procedure.l Difusion_Destino(ip.l,mascara.l,tipo.l,estado.l)
  Protected host.q=$FFFFFFFF-(mascara & $FFFFFFFF),destino.l
  ; Ethernet / IEEE 802.11; excluir tuneles y enlaces sin broadcast (/31, /32).
  If (tipo<>6 And tipo<>71) Or (estado<>4 And estado<>5) Or Not mascara Or Not (host & (host-1))
    ProcedureReturn 0
  EndIf
  If Not Puerto_DireccionValida(IPString(ip)) : ProcedureReturn 0 : EndIf
  destino=ip | host
  If Not Puerto_DireccionValida(IPString(destino)) : ProcedureReturn 0 : EndIf
  ProcedureReturn destino
EndProcedure

Structure RedLocalIPv4
  ip.l
  mascara.l
  destino.l
  indice.l
EndStructure
; Elegir únicamente un origen de la misma subred; en caso de empate, el
; origen que el SO selecciona. Nunca elegir arbitrariamente dos redes solapadas.
Procedure.s Difusion_Origen(Array redes.RedLocalIPv4(1),cantidad.i,destino.s,ruta.s)
  Protected ip.l, i.i, candidato.s, actual.s, mascara.l, mejor.i=-1, bits.i,j.i, ambiguo.b, coincide.b
  If Not Puerto_DireccionValida(destino) : ProcedureReturn "" : EndIf
  ip=Puerto_IPNumero(destino)
  For i=0 To cantidad-1
    mascara=redes(i)\mascara
    If (ip & mascara)<>(redes(i)\ip & mascara) Or ip=redes(i)\destino Or ip=(redes(i)\ip & mascara) Or ip=redes(i)\ip : Continue : EndIf
    bits=0 : For j=0 To 31 : bits+Bool(mascara & (1<<j)) : Next
    actual=IPString(redes(i)\ip)
    If bits>mejor
      mejor=bits : candidato=actual : ambiguo=0 : coincide=Bool(actual=ruta)
    ElseIf bits=mejor And actual<>candidato
      If actual=ruta : candidato=actual : ambiguo=0 : coincide=1
      ElseIf Not coincide : ambiguo=1 : EndIf
    EndIf
  Next
  If ambiguo : ProcedureReturn "" : EndIf
  ProcedureReturn candidato
EndProcedure

CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_IPHELPER,#PB_Constant)
  ; ABI MIB_IPADDRROW: 24 bytes, alineacion DWORD; tabla precedida de DWORD.
  Structure DifusionFilaIP
    ip.l
    indice.l
    mascara.l
    broadcast.l
    reensamblado.l
    reservado.u
    tipo.u
  EndStructure
  ; ABI MIB_IFROW (todos los campos son WCHAR, BYTE o DWORD).
  Structure DifusionFilaInterfaz
    nombre.u[256]
    indice.l
    tipo.l
    mtu.l
    velocidad.l
    longitudMAC.l
    mac.a[8]
    estadoAdmin.l
    estadoOper.l
    contadores.l[14]
    descripcion.a[256]
  EndStructure
  Procedure.i Difusion_Redes(Array redes.RedLocalIPv4(1))
    Protected biblioteca.i,tamano.l,ret.l,*tabla,*fila.DifusionFilaIP,fila.DifusionFilaInterfaz
    Protected i.i,j.i,n.i,cantidad.i,destino.l,duplicado.b,intento.i
    CompilerIf Defined(TD_PRUEBA_IPHELPER,#PB_Constant)
      biblioteca=OpenLibrary(#PB_Any,GetEnvironmentVariable("TD_IPHELPER_DOBLE"))
    CompilerElse
      biblioteca=OpenLibrary(#PB_Any,"iphlpapi.dll")
    CompilerEndIf
    If Not biblioteca : ProcedureReturn 0 : EndIf
    For intento=1 To 3
      ret=CallFunction(biblioteca,"GetIpAddrTable",0,@tamano,0)
      If ret<>122 Or tamano<4 Or tamano>1048576 : Break : EndIf
      *tabla=AllocateMemory(tamano)
      If Not *tabla : Break : EndIf
      ret=CallFunction(biblioteca,"GetIpAddrTable",*tabla,@tamano,0)
      If ret=0
        n=PeekL(*tabla)
        If n>=0 And n<=(MemorySize(*tabla)-4)/SizeOf(DifusionFilaIP)
          For i=0 To n-1
            *fila=*tabla+4+i*SizeOf(DifusionFilaIP)
            ; Evitar consultar interfaces que no pueden aportar una difusion.
            If Not Difusion_Destino(*fila\ip,*fila\mascara,71,5) : Continue : EndIf
            ClearStructure(@fila,DifusionFilaInterfaz) : fila\indice=*fila\indice
            If CallFunction(biblioteca,"GetIfEntry",@fila)<>0 : Continue : EndIf
            destino=Difusion_Destino(*fila\ip,*fila\mascara,fila\tipo,fila\estadoOper)
            If Not destino : Continue : EndIf
            duplicado=0
            For j=0 To cantidad-1 : If redes(j)\ip=*fila\ip And redes(j)\mascara=*fila\mascara : duplicado=1 : Break : EndIf : Next
            If Not duplicado
              redes(cantidad)\ip=*fila\ip : redes(cantidad)\mascara=*fila\mascara : redes(cantidad)\destino=destino : redes(cantidad)\indice=*fila\indice : cantidad+1
              If cantidad>ArraySize(redes()) : Break : EndIf
            EndIf
          Next
        EndIf
      EndIf
      FreeMemory(*tabla) : *tabla=0
      If ret<>122 : Break : EndIf
    Next
    CloseLibrary(biblioteca)
    ProcedureReturn cantidad
  EndProcedure
CompilerEndIf
