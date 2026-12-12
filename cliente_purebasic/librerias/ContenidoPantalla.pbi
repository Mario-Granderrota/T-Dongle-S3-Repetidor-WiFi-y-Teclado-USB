; TFT-02 / ARQ-01: servicio reutilizable. Sin ventanas, radio, archivos ni estado global.
UseSHA2Fingerprint()
#TFT_BYTES = #TFT_ANCHO*#TFT_ALTO*2
#TFT_TIPOS_HISTORIA = "CKPFJMO"
#TFT_TIPOS = "TIAB"+#TFT_TIPOS_HISTORIA
Structure ContenidoPantalla
  datos.a[#TFT_BYTES]
  preparado.b
  tipo.s
  clave.s
  duracion.i
  fase.i
  posicion.i
  ultimoBloque.i
EndStructure
Structure OrdenPantalla
  verbo.s
  argumentos.s
EndStructure
Procedure.i Contenido_RGB565(color.i)
  ProcedureReturn ((Red(color)>>3)<<11)|((Green(color)>>2)<<5)|(Blue(color)>>3)
EndProcedure
Procedure.s Contenido_Firma(clave.s,verbo.s,args.s)
  Protected i.i
  If Len(clave)<>32 : ProcedureReturn "" : EndIf
  For i=1 To 32
    If Not FindString("0123456789ABCDEF",Mid(clave,i,1)) : ProcedureReturn "" : EndIf
  Next
  ProcedureReturn UCase(StringFingerprint("TD1-TFT:"+verbo+":"+args,#PB_Cipher_SHA2|#PB_Cipher_HMAC,256,#PB_Ascii,clave,#PB_Ascii))
EndProcedure
Procedure Contenido_Cancelar(*obj.ContenidoPantalla)
  If Len(*obj\clave) : FillMemory(@*obj\clave,Len(*obj\clave)*2,0) : EndIf
  *obj\clave="" : *obj\fase=0 : *obj\ultimoBloque=0
EndProcedure
Procedure.b Contenido_Iniciar(*obj.ContenidoPantalla,clave.s,duracion.i)
  If (*obj\fase>=1 And *obj\fase<=3) Or Not *obj\preparado Or (Len(*obj\tipo)<>1 Or Not FindString(#TFT_TIPOS,*obj\tipo)) Or (duracion<#TFT_DURACION_MIN_MS And (duracion<>0 Or *obj\tipo="T")) Or duracion>#TFT_DURACION_MAX_MS Or Len(Contenido_Firma(clave,"FIN",""))<>64 : ProcedureReturn #False : EndIf
  *obj\clave=clave : *obj\duracion=duracion : *obj\posicion=0 : *obj\fase=1
  ProcedureReturn #True
EndProcedure
Procedure.b Contenido_Siguiente(*obj.ContenidoPantalla,*orden.OrdenPantalla)
  Protected args.s,dominio.s,etiqueta.s
  ClearStructure(*orden,OrdenPantalla)
  Select *obj\fase
    Case 1
      *orden\verbo="PANTALLA_INICIO" : dominio="INICIO"
      args=*obj\tipo+" "+Str(*obj\duracion)+" "+Str(#TFT_BYTES)
    Case 2
      *orden\verbo="PANTALLA_BLOQUE" : dominio="BLOQUE"
      *obj\ultimoBloque=#TFT_BLOQUE : If *obj\ultimoBloque>#TFT_BYTES-*obj\posicion : *obj\ultimoBloque=#TFT_BYTES-*obj\posicion : EndIf
      args=Str(*obj\posicion)+" "+TD1_HexDatos(@*obj\datos[*obj\posicion],*obj\ultimoBloque)
    Case 3
      *orden\verbo="PANTALLA_FIN" : dominio="FIN"
    Default : ProcedureReturn #False
  EndSelect
  etiqueta=Contenido_Firma(*obj\clave,dominio,args)
  If Len(etiqueta)<>64 : Contenido_Cancelar(*obj) : ProcedureReturn #False : EndIf
  If args<>"" : args+" " : EndIf
  *orden\argumentos=args+etiqueta
  ProcedureReturn #True
EndProcedure
Procedure.b Contenido_Aceptar(*obj.ContenidoPantalla,verbo.s,cuerpo.s)
  Select *obj\fase
    Case 1
      If verbo<>"PANTALLA_INICIO" Or cuerpo<>"RECIBIDOS=0" : Contenido_Cancelar(*obj) : ProcedureReturn #False : EndIf
      *obj\fase=2
    Case 2
      If verbo<>"PANTALLA_BLOQUE" Or cuerpo<>"RECIBIDOS="+Str(*obj\posicion+*obj\ultimoBloque) : Contenido_Cancelar(*obj) : ProcedureReturn #False : EndIf
      *obj\posicion+*obj\ultimoBloque
      If *obj\posicion=#TFT_BYTES : *obj\fase=3 : EndIf
    Case 3
      If verbo<>"PANTALLA_FIN" Or cuerpo<>"TFT_VISIBLE" : Contenido_Cancelar(*obj) : ProcedureReturn #False : EndIf
      Contenido_Cancelar(*obj) : *obj\fase=4
    Default : ProcedureReturn #False
  EndSelect
  ProcedureReturn #True
EndProcedure
