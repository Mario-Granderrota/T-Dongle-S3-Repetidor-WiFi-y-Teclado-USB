; Canal de sesion: PBKDF2-HMAC-SHA256, AES-256-CBC/PKCS7 y Encrypt-then-MAC.
UseSHA2Fingerprint()
Structure SeguridadTD
  preparada.b
  vinculada.b
  nonce.s
  cliente.s
  maestra.s
  mac.s
  recuperacion.s
  accion.s
  contador.q
  aes.a[32]
  datos.a[1312]
  salida.a[1312]
  iv.a[16]
EndStructure
Procedure.s Seguro_Hex(*p,n.i)
  Protected s.s,i.i,v.i,alto.i,bajo.i
  If Not *p Or n<1 Or n>1312 : ProcedureReturn "" : EndIf
  s=Space(n*2)
  For i=0 To n-1
    v=PeekA(*p+i) : alto=v>>4 : bajo=v&15
    If alto<10 : alto+48 : Else : alto+55 : EndIf
    If bajo<10 : bajo+48 : Else : bajo+55 : EndIf
    PokeU(@s+i*4,alto) : PokeU(@s+i*4+2,bajo)
  Next
  ProcedureReturn s
EndProcedure
Procedure.i Seguro_DigitoHex(codigo.i)
  ; El canal exige mayusculas ASCII, igual que la implementacion anterior.
  If codigo>=48 And codigo<=57 : ProcedureReturn codigo-48 : EndIf
  If codigo>=65 And codigo<=70 : ProcedureReturn codigo-55 : EndIf
  ProcedureReturn -1
EndProcedure
Procedure.i Seguro_DesdeHex(s.s,*p,cap.i)
  Protected i.i,a.i,b.i,longitud.i=Len(s),n.i=longitud/2
  If longitud%2 Or n<1 Or n>cap Or Not *p : ProcedureReturn 0 : EndIf
  For i=0 To n-1
    a=Seguro_DigitoHex(PeekU(@s+i*4)) : b=Seguro_DigitoHex(PeekU(@s+i*4+2))
    If a<0 Or b<0 : ProcedureReturn 0 : EndIf
    PokeA(*p+i,a*16+b)
  Next
  ProcedureReturn n
EndProcedure
Procedure.s Seguro_Pin(texto.s)
  Protected i.i
  texto=UCase(RemoveString(RemoveString(Trim(texto),"-")," "))
  If Len(texto)<>#SEG_PIN_CARACTERES : ProcedureReturn "" : EndIf
  For i=1 To Len(texto)
    If Not FindString("ABCDEFGHJKLMNPQRSTUVWXYZ23456789",Mid(texto,i,1)) : ProcedureReturn "" : EndIf
  Next
  ProcedureReturn texto
EndProcedure
Procedure.s Seguro_Hmac(clave.s,texto.s)
  ProcedureReturn UCase(StringFingerprint(texto,#PB_Cipher_SHA2|#PB_Cipher_HMAC,256,#PB_Ascii,clave,#PB_Ascii))
EndProcedure
Procedure.b Seguro_Iguales(a.s,b.s)
  Protected i.i,v.i,n.i=Len(a)
  If n<>Len(b) : ProcedureReturn #False : EndIf
  For i=0 To n-1 : v = v | (PeekU(@a+i*2) ! PeekU(@b+i*2)) : Next
  ProcedureReturn Bool(v=0)
EndProcedure
Procedure.b Seguro_MacIgual(a.s,b.s)
  If Len(a)<>64 Or Len(b)<>64 : ProcedureReturn #False : EndIf
  ProcedureReturn Seguro_Iguales(a,b)
EndProcedure
Procedure Seguro_LimpiarTrabajo(*obj.SeguridadTD)
  FillMemory(@*obj\datos[0],1312,0) : FillMemory(@*obj\salida[0],1312,0) : FillMemory(@*obj\iv[0],16,0)
EndProcedure
Procedure Seguro_Cerrar(*obj.SeguridadTD)
  FillMemory(@*obj\aes[0],32,0) : Seguro_LimpiarTrabajo(*obj)
  *obj\maestra="" : *obj\recuperacion="" : *obj\mac="" : *obj\accion="" : *obj\cliente="" : *obj\nonce="" : *obj\preparada=0 : *obj\vinculada=0 : *obj\contador=0
EndProcedure
Procedure.b Seguro_Preparar(*obj.SeguridadTD,pin.s,nonce.s)
  Protected Dim temporal.a(31)
  Protected Dim azar.a(15)
  Seguro_Cerrar(*obj) : pin=Seguro_Pin(pin)
  If pin="" Or Len(nonce)<>32 Or Seguro_DesdeHex(nonce,@azar(0),16)<>16 : ProcedureReturn #False : EndIf
  If Not DeriveCipherKey(pin,"TD8:"+nonce,#SEG_ITERACIONES,@temporal(0),256,#PB_Cipher_SHA2,256) : FillMemory(@temporal(0),32,0) : ProcedureReturn #False : EndIf
  *obj\maestra=Seguro_Hex(@temporal(0),32) : FillMemory(@temporal(0),32,0)
  If Not OpenCryptRandom() : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  If Not CryptRandomData(@azar(0),16) : CloseCryptRandom() : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  CloseCryptRandom() : *obj\cliente=Seguro_Hex(@azar(0),16) : *obj\nonce=nonce : *obj\preparada=1
  ProcedureReturn #True
EndProcedure
Procedure.s Seguro_Prueba(*obj.SeguridadTD)
  If Not *obj\preparada : ProcedureReturn "" : EndIf
  ProcedureReturn *obj\cliente+" "+Seguro_Hmac(*obj\maestra,"TD8-PAR:"+*obj\nonce+":"+*obj\cliente)
EndProcedure
Procedure.b Seguro_PrepararReanudacion(*obj.SeguridadTD,*reserva.SeguridadTD,nonce.s)
  Protected Dim azar.a(15)
  If Not *reserva\vinculada Or Len(*reserva\mac)<>64 Or Seguro_DesdeHex(nonce,@azar(0),16)<>16 : ProcedureReturn #False : EndIf
  Seguro_Cerrar(*obj)
  If Not OpenCryptRandom() : ProcedureReturn #False : EndIf
  If Not CryptRandomData(@azar(0),16) : CloseCryptRandom() : ProcedureReturn #False : EndIf
  CloseCryptRandom() : *obj\nonce=nonce : *obj\cliente=Seguro_Hex(@azar(0),16)
  *obj\maestra=*reserva\mac : *obj\preparada=1 : ProcedureReturn #True
EndProcedure
Procedure.s Seguro_PruebaReanudacion(*obj.SeguridadTD)
  ProcedureReturn *obj\cliente+" "+Seguro_Hmac(*obj\maestra,"TD13-R:"+*obj\nonce+":"+*obj\cliente)
EndProcedure
Procedure.b Seguro_AceptarReanudacion(*obj.SeguridadTD,prueba.s)
  Protected contexto.s=*obj\nonce+":"+*obj\cliente
  If Not *obj\preparada Or Not Seguro_MacIgual(prueba,Seguro_Hmac(*obj\maestra,"TD13-R-OK:"+contexto)) : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  If Seguro_DesdeHex(Seguro_Hmac(*obj\maestra,"TD13-R-ENC:"+contexto),@*obj\aes[0],32)<>32 : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\mac=Seguro_Hmac(*obj\maestra,"TD13-R-MAC:"+contexto) : *obj\accion=Left(Seguro_Hmac(*obj\maestra,"TD13-R-ACT:"+contexto),32)
  If Len(*obj\mac)<>64 Or Len(*obj\accion)<>32 : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\recuperacion=*obj\maestra
  *obj\maestra="" : *obj\preparada=0 : *obj\vinculada=1 : *obj\contador=0 : ProcedureReturn #True
EndProcedure
Procedure.b Seguro_Aceptar(*obj.SeguridadTD,prueba.s)
  Protected contexto.s=*obj\nonce+":"+*obj\cliente
  If Not *obj\preparada Or Not Seguro_MacIgual(prueba,Seguro_Hmac(*obj\maestra,"TD8-OK:"+contexto)) : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  If Seguro_DesdeHex(Seguro_Hmac(*obj\maestra,"TD8-ENC:"+contexto),@*obj\aes[0],32)<>32 : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\recuperacion=Seguro_Hmac(*obj\maestra,"TD14-RES:"+contexto)
  If Len(*obj\recuperacion)<>64 : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\mac=Seguro_Hmac(*obj\maestra,"TD8-MAC:"+contexto) : *obj\accion=Left(Seguro_Hmac(*obj\maestra,"TD8-ACT:"+contexto),32)
  If Len(*obj\mac)<>64 Or Len(*obj\accion)<>32 : Seguro_Cerrar(*obj) : ProcedureReturn #False : EndIf
  *obj\maestra="" : *obj\preparada=0 : *obj\vinculada=1 : *obj\contador=0 : ProcedureReturn #True
EndProcedure
Procedure.s Seguro_EnvolverInterno(*obj.SeguridadTD,id.q,plano.s)
  Protected n.i=Len(plano),p.i,iv.s,cifrado.s,firma.s
  If Not *obj\vinculada Or Len(*obj\mac)<>64 Or n<1 Or n>512 Or *obj\contador>=4294967295 : ProcedureReturn "" : EndIf
  p=16-n%16 : PokeS(@*obj\datos[0],plano,-1,#PB_Ascii|#PB_String_NoZero) : FillMemory(@*obj\datos[n],p,p)
  If Not OpenCryptRandom() : ProcedureReturn "" : EndIf
  If Not CryptRandomData(@*obj\iv[0],16) : CloseCryptRandom() : ProcedureReturn "" : EndIf
  CloseCryptRandom()
  If Not AESEncoder(@*obj\datos[0],@*obj\salida[0],n+p,@*obj\aes[0],256,@*obj\iv[0],#PB_Cipher_CBC) : ProcedureReturn "" : EndIf
  *obj\contador+1 : iv=Seguro_Hex(@*obj\iv[0],16) : cifrado=Seguro_Hex(@*obj\salida[0],n+p)
  firma=Seguro_Hmac(*obj\mac,"TD8:C:"+*obj\nonce+":"+*obj\cliente+":"+Str(id)+":"+Str(*obj\contador)+":"+iv+":"+cifrado)
  If Len(firma)<>64 : ProcedureReturn "" : EndIf
  ProcedureReturn Str(*obj\contador)+" "+iv+" "+cifrado+" "+firma
EndProcedure
Procedure.s Seguro_DescifrarInterno(*obj.SeguridadTD,id.q,cuerpo.s)
  Protected seq.s,iv.s,cifrado.s,firma.s,n.i,p.i,i.i,numero.Quad
  If Not *obj\vinculada Or Len(*obj\mac)<>64 Or CountString(cuerpo," ")<>4 Or StringField(cuerpo,1," ")<>"CIFRADO" : ProcedureReturn "" : EndIf
  seq=StringField(cuerpo,2," ") : iv=StringField(cuerpo,3," ") : cifrado=StringField(cuerpo,4," ") : firma=StringField(cuerpo,5," ")
  If Not TD1_Entero(seq,@numero) Or numero\q<>*obj\contador Or numero\q=0 : ProcedureReturn "" : EndIf
  If Not Seguro_MacIgual(firma,Seguro_Hmac(*obj\mac,"TD8:S:"+*obj\nonce+":"+*obj\cliente+":"+Str(id)+":"+seq+":"+iv+":"+cifrado)) : ProcedureReturn "" : EndIf
  If Seguro_DesdeHex(iv,@*obj\iv[0],16)<>16 : ProcedureReturn "" : EndIf
  n=Seguro_DesdeHex(cifrado,@*obj\datos[0],1296)
  If n<16 Or n%16 Or Not AESDecoder(@*obj\datos[0],@*obj\salida[0],n,@*obj\aes[0],256,@*obj\iv[0],#PB_Cipher_CBC) : ProcedureReturn "" : EndIf
  p=*obj\salida[n-1] : If p<1 Or p>16 Or p>n : ProcedureReturn "" : EndIf
  For i=n-p To n-1 : If *obj\salida[i]<>p : ProcedureReturn "" : EndIf : Next
  n=n-p : If n<1 Or n>1280 : ProcedureReturn "" : EndIf
  For i=0 To n-1 : If *obj\salida[i]<32 Or *obj\salida[i]>126 : ProcedureReturn "" : EndIf : Next
  ProcedureReturn PeekS(@*obj\salida[0],n,#PB_Ascii)
EndProcedure

Procedure.s Seguro_Envolver(*obj.SeguridadTD,id.q,plano.s)
  Protected resultado.s=Seguro_EnvolverInterno(*obj,id,plano)
  Seguro_LimpiarTrabajo(*obj)
  ProcedureReturn resultado
EndProcedure
Procedure.s Seguro_Descifrar(*obj.SeguridadTD,id.q,cuerpo.s)
  Protected resultado.s=Seguro_DescifrarInterno(*obj,id,cuerpo)
  Seguro_LimpiarTrabajo(*obj)
  ProcedureReturn resultado
EndProcedure
