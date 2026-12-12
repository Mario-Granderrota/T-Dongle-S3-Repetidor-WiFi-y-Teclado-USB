; HID-02/03/04/05: validar texto antes de transmitir, respetar permiso local; no API alternativa.
; Solo texto imprimible del mapa generado, no captura global de teclado.
; El canal vinculado carga un trabajo completo; solo BOOT inicia la emision local.
UseSHA2Fingerprint()
Procedure.b Teclado_ClaveValida(clave.s)
  Protected i.i
  If Len(clave)<>32 : ProcedureReturn #False : EndIf
  For i=1 To 32
    If Not FindString("0123456789ABCDEF",Mid(clave,i,1)) : ProcedureReturn #False : EndIf
  Next
  ProcedureReturn #True
EndProcedure
Procedure.s Teclado_ErrorTexto(texto.s)
  Protected i.i,c.i
  If Len(texto)<1 Or Len(texto)>24 : ProcedureReturn "Escribe entre 1 y 24 caracteres." : EndIf
  For i=1 To Len(texto)
    c=Asc(Mid(texto,i,1))
    If Not Teclado_CaracterValido(c) : ProcedureReturn "Carácter no admitido en posición "+Str(i)+" (U+"+RSet(Hex(c),4,"0")+")." : EndIf
  Next
  ProcedureReturn ""
EndProcedure
Procedure.s Teclado_Firmar(clave.s,texto.s)
  Protected hex.s,etiqueta.s
  clave=UCase(clave)
  If Not Teclado_ClaveValida(clave) Or Teclado_ErrorTexto(texto)<>"" : ProcedureReturn "" : EndIf
  hex=TD1_HexTexto(texto)
  If hex="" : ProcedureReturn "" : EndIf
  etiqueta=UCase(StringFingerprint("TD1-HID:"+hex,#PB_Cipher_SHA2|#PB_Cipher_HMAC,256,#PB_Ascii,clave,#PB_Ascii))
  If Len(etiqueta)<>64 : ProcedureReturn "" : EndIf
  ProcedureReturn hex+" "+etiqueta
EndProcedure
