; Contrato TD1 portable. ASCII estricto, limites de memoria y enteros uint32.
EnableExplicit

#TD1_MAX_RESPUESTA = #TD_MAX_RESPUESTA

Structure TD1_Lector
  texto.s
  descartar.b
  usados.i
  datos.a[#TD1_MAX_RESPUESTA]
EndStructure

Structure TD1_Respuesta
  identificador.q
  correcta.b
  cuerpo.s
EndStructure

Procedure.b TD1_Entero(texto.s, *valor.Quad)
  Protected indice.i, digito.i, numero.q
  If texto = "" Or Len(texto) > 10 : ProcedureReturn #False : EndIf
  For indice = 1 To Len(texto)
    digito = PeekU(@texto+(indice-1)*2) - 48
    If digito < 0 Or digito > 9 : ProcedureReturn #False : EndIf
    numero = numero * 10 + digito
    If numero > 4294967295 : ProcedureReturn #False : EndIf
  Next
  *valor\q = numero
  ProcedureReturn #True
EndProcedure

Procedure TD1_Reiniciar(*lector.TD1_Lector)
  *lector\texto = ""
  *lector\descartar = #False
  *lector\usados = 0
EndProcedure

; 1: linea lista; -1: malformada; 0: incompleta. Tras 1, usar Reiniciar.
Procedure.i TD1_RecibirByte(*lector.TD1_Lector, valor.i)
  If valor = 10
    If *lector\descartar
      TD1_Reiniciar(*lector)
      ProcedureReturn -1
    EndIf
    If *lector\usados = 0 : ProcedureReturn -1 : EndIf
    *lector\texto=PeekS(@*lector\datos[0],*lector\usados,#PB_Ascii)
    ProcedureReturn 1
  EndIf
  If *lector\descartar : ProcedureReturn 0 : EndIf
  If valor < 32 Or valor > 126 Or *lector\usados >= #TD1_MAX_RESPUESTA
    *lector\descartar = #True
    *lector\texto = ""
  Else
    *lector\datos[*lector\usados]=valor : *lector\usados+1
  EndIf
  ProcedureReturn 0
EndProcedure

Procedure.b TD1_Analizar(texto.s, *respuesta.TD1_Respuesta)
  Protected primero.i, segundo.i, indice.i, codigo.i, estado.s
  Protected valor.Quad
  ClearStructure(*respuesta, TD1_Respuesta)
  If Len(texto) > #TD1_MAX_RESPUESTA Or Left(texto, 4) <> "TD1 "
    ProcedureReturn #False
  EndIf
  For indice = 1 To Len(texto)
    codigo = PeekU(@texto+(indice-1)*2)
    If codigo < 32 Or codigo > 126 : ProcedureReturn #False : EndIf
  Next
  primero = FindString(texto, " ", 5)
  If primero = 0 Or TD1_Entero(Mid(texto, 5, primero - 5), @valor) = 0
    ProcedureReturn #False
  EndIf
  segundo = FindString(texto, " ", primero + 1)
  If segundo = 0 Or segundo = Len(texto) : ProcedureReturn #False : EndIf
  estado = Mid(texto, primero + 1, segundo - primero - 1)
  If estado <> "OK" And estado <> "ERR" : ProcedureReturn #False : EndIf
  If valor\q = 0 And estado <> "ERR" : ProcedureReturn #False : EndIf
  *respuesta\identificador = valor\q
  *respuesta\correcta = Bool(estado = "OK")
  *respuesta\cuerpo = Mid(texto, segundo + 1)
  ProcedureReturn #True
EndProcedure

; Solo tokens completos: RAM no coincide con MIN_HEAP ni RAM_EXTRA.
Procedure.i TD1_PosicionCampo(cuerpo.s,prefijo.s,inicio.i=1)
  Protected posicion.i
  ; El prefijo incluye '='. Un token no puede contener espacios.
  If FindString(prefijo," ") : ProcedureReturn 0 : EndIf
  Repeat
    posicion=FindString(cuerpo,prefijo,inicio)
    If Not posicion : ProcedureReturn 0 : EndIf
    If posicion=1 : ProcedureReturn posicion : EndIf
    If PeekU(@cuerpo+(posicion-2)*2)=32 : ProcedureReturn posicion : EndIf
    inicio=posicion+1
  ForEver
EndProcedure
Procedure.s TD1_Campo(cuerpo.s, clave.s)
  Protected prefijo.s=clave+"=",inicio.i,fin.i
  inicio=TD1_PosicionCampo(cuerpo,prefijo)
  If Not inicio : ProcedureReturn "" : EndIf
  inicio+Len(prefijo)
  fin=FindString(cuerpo," ",inicio)
  If fin : ProcedureReturn Mid(cuerpo,inicio,fin-inicio) : EndIf
  ProcedureReturn Mid(cuerpo,inicio)
EndProcedure

; Una sola cadena de longitud conocida; sin Hex/RSet ni concatenar por byte.
Procedure.s TD1_HexDatos(*datos,cantidad.i)
  Protected indice,valor,alto,bajo,salida.s
  If Not *datos Or cantidad<1 Or cantidad>256 : ProcedureReturn "" : EndIf
  salida=Space(cantidad*2)
  For indice=0 To cantidad-1
    valor=PeekA(*datos+indice) : alto=valor>>4 : bajo=valor&15
    If alto<10 : alto+48 : Else : alto+55 : EndIf
    If bajo<10 : bajo+48 : Else : bajo+55 : EndIf
    PokeU(@salida+indice*4,alto) : PokeU(@salida+indice*4+2,bajo)
  Next
  ProcedureReturn salida
EndProcedure
Procedure.s TD1_HexTexto(texto.s)
  Protected cantidad=StringByteLength(texto,#PB_UTF8),*datos,salida.s
  If cantidad<1 Or cantidad>256 : ProcedureReturn "" : EndIf
  *datos=UTF8(texto) : If Not *datos : ProcedureReturn "" : EndIf
  salida=TD1_HexDatos(*datos,cantidad) : FreeMemory(*datos) : ProcedureReturn salida
EndProcedure
Procedure.s TD1_DesdeHex(texto.s)
  Protected n=Len(texto),indice,a,b,*datos,salida.s
  If n<2 Or n>126 Or n%2 : ProcedureReturn "" : EndIf
  *datos=AllocateMemory(n/2+1) : If Not *datos : ProcedureReturn "" : EndIf
  For indice=0 To n/2-1
    a=FindString("0123456789ABCDEF",UCase(Mid(texto,indice*2+1,1)))-1
    b=FindString("0123456789ABCDEF",UCase(Mid(texto,indice*2+2,1)))-1
    If a<0 Or b<0 Or a*16+b<32 Or a*16+b=127 : FreeMemory(*datos) : ProcedureReturn "" : EndIf
    PokeA(*datos+indice,a*16+b)
  Next
  salida=PeekS(*datos,n/2,#PB_UTF8) : FreeMemory(*datos)
  If TD1_HexTexto(salida)<>UCase(texto) : ProcedureReturn "" : EndIf
  ProcedureReturn salida
EndProcedure
Procedure.b TD1_SsidValido(texto.s)
  Protected indice,c,n=StringByteLength(texto,#PB_UTF8)
  If n<1 Or n>32 : ProcedureReturn #False : EndIf
  For indice=1 To Len(texto)
    c=Asc(Mid(texto,indice,1)) : If c<32 Or c=127 : ProcedureReturn #False : EndIf
  Next
  ProcedureReturn #True
EndProcedure
Procedure.s TD1_Clave(texto.s)
  Protected indice,c
  If texto="" : ProcedureReturn "-" : EndIf
  If Len(texto)<8 Or Len(texto)>63 : ProcedureReturn "" : EndIf
  For indice=1 To Len(texto)
    c=PeekU(@texto+(indice-1)*2) : If c<32 Or c>126 : ProcedureReturn "" : EndIf
  Next
  ProcedureReturn TD1_HexTexto(texto)
EndProcedure
Procedure.s TD1_Orden(identificador.q,verbo.s,argumentos.s="")
  Protected texto.s,indice.i,c.i,n.i=TD_Argumentos(verbo),valor.Quad
  If identificador<1 Or identificador>4294967295 Or n<0 : ProcedureReturn "" : EndIf
  If n=0
    If argumentos<>"" : ProcedureReturn "" : EndIf
  Else
    If argumentos="" Or Left(argumentos,1)=" " Or Right(argumentos,1)=" " Or FindString(argumentos,"  ") Or CountString(argumentos," ")<>n-1 : ProcedureReturn "" : EndIf
  EndIf
  Select verbo
    Case "POTENCIA"
      If Not TD1_Entero(argumentos,@valor) Or Not TD_PotenciaValida(valor\q) : ProcedureReturn "" : EndIf
    Case "BRILLO"
      If Not TD1_Entero(argumentos,@valor) Or valor\q>255 : ProcedureReturn "" : EndIf
    Case "PAGINA"
      If Not TD1_Entero(argumentos,@valor) Or valor\q>2 : ProcedureReturn "" : EndIf
    Case "CONFIG_EDITAR"
      Protected ssid1.s=TD1_DesdeHex(StringField(argumentos,1," ")),ssid2.s=TD1_DesdeHex(StringField(argumentos,3," ")),clave.s,k.i
      If Not TD1_SsidValido(ssid1) Or Not TD1_SsidValido(ssid2) : ProcedureReturn "" : EndIf
      For k=2 To 4 Step 2
        clave=StringField(argumentos,k," ")
        If clave<>"-" And Not (k=4 And clave="=")
          If TD1_Clave(TD1_DesdeHex(clave))<>UCase(clave) : ProcedureReturn "" : EndIf
        EndIf
      Next
  EndSelect
  texto="TD1 "+Str(identificador)+" "+verbo
  If argumentos<>"" : texto+" "+argumentos : EndIf
  If Len(texto)>#TD_MAX_ORDEN : ProcedureReturn "" : EndIf
  For indice=1 To Len(texto)
    c=PeekU(@texto+(indice-1)*2) : If c<32 Or c>126 : ProcedureReturn "" : EndIf
  Next
  ProcedureReturn texto+#LF$
EndProcedure

; Indice por muestra: pertenece a la instancia de aplicacion, no al proceso.
Structure TD1_CampoIndexado
  valor.s
  repeticiones.i
EndStructure
Structure TD1_IndiceEstado
  Map campos.TD1_CampoIndexado()
EndStructure
Procedure.s TD1_ValorEstado(*obj.TD1_IndiceEstado,clave.s)
  If FindMapElement(*obj\campos(),clave) : ProcedureReturn *obj\campos()\valor : EndIf
  ProcedureReturn ""
EndProcedure
; Recorrer tokens una sola vez. Los campos desconocidos no cambian el contrato.
Procedure.b TD1_IndexarEstado(cuerpo.s,*obj.TD1_IndiceEstado)
  Protected inicio.i=1,fin.i,igual.i,n.i=Len(cuerpo),clave.s,valor.s,i.i,bytesTFT.Quad
  ClearMap(*obj\campos())
  If n>#TD1_MAX_RESPUESTA : ProcedureReturn #False : EndIf
  While inicio<=n
    fin=FindString(cuerpo," ",inicio) : If Not fin : fin=n+1 : EndIf
    If fin>inicio
      igual=FindString(cuerpo,"=",inicio)
      If igual>inicio And igual<fin
        clave=Mid(cuerpo,inicio,igual-inicio)
        If FindMapElement(*obj\campos(),clave)
          *obj\campos()\repeticiones+1
        Else
          *obj\campos(clave)\valor=Mid(cuerpo,igual+1,fin-igual-1)
          *obj\campos()\repeticiones=1
        EndIf
      EndIf
    EndIf
    inicio=fin+1
  Wend
  For i=1 To #TD_CAMPOS_ESTADO
    If Not FindMapElement(*obj\campos(),TD_CampoEstado(i)) : ProcedureReturn #False : EndIf
    If *obj\campos()\repeticiones<>1 Or *obj\campos()\valor="" : ProcedureReturn #False : EndIf
  Next
  valor=TD1_ValorEstado(*obj,"USB_PERFIL")
  If valor<>"CDC" And valor<>"HID" : ProcedureReturn #False : EndIf
  For i=1 To 13
    clave=StringField("CPU_OK TEMP_OK PARADA RADIO_OFF WIFI AP NAT CLIENTE CLIENTE_OK TX_OK PWM_OK USB_OK IE_OK",i," ")
    valor=TD1_ValorEstado(*obj,clave)
    If valor<>"0" And valor<>"1" : ProcedureReturn #False : EndIf
  Next
  Select TD1_ValorEstado(*obj,"TFT_REMOTA")
    Case "REPOSO","PERMISO","ARMADA","RECIBIENDO","VISIBLE"
    Default : ProcedureReturn #False
  EndSelect
  If Not TD1_Entero(TD1_ValorEstado(*obj,"TFT_BYTES"),@bytesTFT) Or bytesTFT\q>#TFT_ANCHO*#TFT_ALTO*2 : ProcedureReturn #False : EndIf
  ProcedureReturn #True
EndProcedure
Procedure.b TD1_EstadoCompleto(cuerpo.s)
  Protected indice.TD1_IndiceEstado
  ProcedureReturn TD1_IndexarEstado(cuerpo,@indice)
EndProcedure
