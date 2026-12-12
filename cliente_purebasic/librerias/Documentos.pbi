; Documentos completos. Nunca se envian al abrirlos: primero se revisan y se confirma BOOT.
#DOC_MAX_BYTES=32768
Procedure.s Documento_Normalizar(texto.s)
  texto=ReplaceString(texto,#CRLF$,#LF$) : ProcedureReturn ReplaceString(texto,#CR$,#LF$)
EndProcedure
Procedure.s Documento_Adaptar(texto.s)
  texto=Documento_Normalizar(texto)
  texto=ReplaceString(texto,Chr($2018),"'") : texto=ReplaceString(texto,Chr($2019),"'")
  texto=ReplaceString(texto,Chr($201C),Chr(34)) : texto=ReplaceString(texto,Chr($201D),Chr(34))
  texto=ReplaceString(texto,Chr($2013),"-") : texto=ReplaceString(texto,Chr($2014),"--")
  texto=ReplaceString(texto,Chr($2026),"...") : ProcedureReturn ReplaceString(texto,Chr($A0)," ")
EndProcedure
Procedure.i Documento_Pulsos(texto.s)
  Protected i.i,c.i,total.i,n.i=Len(texto)
  For i=0 To n-1
    c=PeekU(@texto+i*2) : total+1
    Select c
      Case 225,233,237,243,250,193,201,205,211,218,252,220,94,96,126 : total+1
    EndSelect
  Next
  ProcedureReturn total
EndProcedure
Procedure.s Documento_Error(texto.s)
  Protected i.i,c.i,linea.i=1,columna.i=1,n.i=Len(texto)
  If texto="" : ProcedureReturn "Escribe o abre un documento TXT." : EndIf
  If StringByteLength(texto,#PB_UTF8)>#DOC_MAX_BYTES : ProcedureReturn "El documento supera 32 KiB en UTF-8. Divide el escrito antes de enviarlo." : EndIf
  For i=0 To n-1
    c=PeekU(@texto+i*2)
    If Not Teclado_CaracterValido(c) : ProcedureReturn "Carácter no admitido U+"+RSet(Hex(c),4,"0")+" en línea "+Str(linea)+", columna "+Str(columna)+". Puedes adaptar comillas/guiones o editarlo." : EndIf
    If c=10 : linea+1 : columna=1 : Else : columna+1 : EndIf
  Next
  ProcedureReturn ""
EndProcedure
; Cache de la vista, no autoridad de envio. El boton Enviar revalida.
Structure DocumentoResumen
  valido.b
  texto.s
  error.s
  caracteres.i
  bytes.i
  pulsos.i
EndStructure
Procedure.b Documento_Resumir(*obj.DocumentoResumen,texto.s)
  ; El llamador normaliza el texto una vez por lectura del editor.
  If *obj\valido And *obj\texto=texto : ProcedureReturn #False : EndIf
  *obj\texto=texto : *obj\caracteres=Len(texto) : *obj\bytes=StringByteLength(texto,#PB_UTF8)
  *obj\pulsos=Documento_Pulsos(texto) : *obj\error=Documento_Error(texto) : *obj\valido=1
  ProcedureReturn #True
EndProcedure
Procedure.b Documento_UTF8(*datos,n.i)
  Protected i.i,c.i,k.i,resto.i,minimo.i,codigo.i
  While i<n
    c=PeekA(*datos+i) : i+1
    If c<128 : Continue : EndIf
    If c>=$C2 And c<=$DF : resto=1 : codigo=c&31 : minimo=$80
    ElseIf c>=$E0 And c<=$EF : resto=2 : codigo=c&15 : minimo=$800
    ElseIf c>=$F0 And c<=$F4 : resto=3 : codigo=c&7 : minimo=$10000
    Else : ProcedureReturn #False : EndIf
    If resto>n-i : ProcedureReturn #False : EndIf
    For k=1 To resto
      c=PeekA(*datos+i) : i+1 : If (c&$C0)<>$80 : ProcedureReturn #False : EndIf
      codigo=(codigo<<6)|(c&63)
    Next
    If codigo<minimo Or codigo>$10FFFF Or (codigo>=$D800 And codigo<=$DFFF) : ProcedureReturn #False : EndIf
  Wend
  ProcedureReturn #True
EndProcedure
Procedure.s Documento_CP1252(*datos,n.i)
  Protected i.i,c.i,salida.s
  Dim especiales.i(31)
  Restore Documento_Codigos1252
  For i=0 To 31 : Read.i especiales(i) : Next
  For i=0 To n-1
    c=PeekA(*datos+i) : If c>=128 And c<160 : c=especiales(c-128) : EndIf
    salida+Chr(c)
  Next
  ProcedureReturn salida
EndProcedure
Procedure.s Documento_Leer(ruta.s,*salida.String)
  Protected f.i,n.q,*datos,*inicio,cantidad.i,i.i,c.i,texto.s
  f=ReadFile(#PB_Any,ruta) : If Not f : ProcedureReturn "No se pudo abrir el archivo." : EndIf
  n=Lof(f)
  If n<0 Or n>131072 : CloseFile(f) : ProcedureReturn "El TXT es demasiado grande para el editor (máximo de lectura: 128 KiB)." : EndIf
  *datos=AllocateMemory(n+4) : If Not *datos : CloseFile(f) : ProcedureReturn "No hay memoria para el archivo." : EndIf
  If ReadData(f,*datos,n)<>n : FreeMemory(*datos) : CloseFile(f) : ProcedureReturn "Lectura incompleta del archivo." : EndIf
  CloseFile(f) : *inicio=*datos : cantidad=n
  If n>=2 And PeekA(*datos)=$FF And PeekA(*datos+1)=$FE
    If (n-2)%2 : FreeMemory(*datos) : ProcedureReturn "UTF-16 LE incompleto." : EndIf
    For i=2 To n-1 Step 2 : If PeekA(*datos+i)=0 And PeekA(*datos+i+1)=0 : FreeMemory(*datos) : ProcedureReturn "El archivo contiene NUL; no es un TXT admitido." : EndIf : Next
    texto=PeekS(*datos+2,(n-2)/2,#PB_Unicode)
  ElseIf n>=2 And PeekA(*datos)=$FE And PeekA(*datos+1)=$FF
    If (n-2)%2 : FreeMemory(*datos) : ProcedureReturn "UTF-16 BE incompleto." : EndIf
    For i=2 To n-1 Step 2 : c=(PeekA(*datos+i)<<8)|PeekA(*datos+i+1) : If c=0 : FreeMemory(*datos) : ProcedureReturn "El archivo contiene NUL." : EndIf
      texto+Chr(c) : Next
  Else
    If n>=3 And PeekA(*datos)=$EF And PeekA(*datos+1)=$BB And PeekA(*datos+2)=$BF : *inicio+3 : cantidad-3 : EndIf
    For i=0 To cantidad-1 : If PeekA(*inicio+i)=0 : FreeMemory(*datos) : ProcedureReturn "El archivo contiene NUL; no se ha truncado ni cargado." : EndIf : Next
    If Documento_UTF8(*inicio,cantidad) : texto=PeekS(*inicio,-1,#PB_UTF8) : Else : texto=Documento_CP1252(*inicio,cantidad) : EndIf
  EndIf
  FreeMemory(*datos) : *salida\s=Documento_Normalizar(texto)
  ProcedureReturn ""
EndProcedure
Procedure.s Documento_Guardar(ruta.s,texto.s)
  Protected f.i,*datos,n.i
  texto=Documento_Normalizar(texto) : n=StringByteLength(texto,#PB_UTF8)
  *datos=UTF8(texto) : If Not *datos : ProcedureReturn "No hay memoria para guardar." : EndIf
  f=CreateFile(#PB_Any,ruta) : If Not f : FreeMemory(*datos) : ProcedureReturn "No se pudo crear el archivo." : EndIf
  If WriteData(f,*datos,n)<>n : CloseFile(f) : FreeMemory(*datos) : ProcedureReturn "No se pudo guardar todo el documento." : EndIf
  CloseFile(f) : FreeMemory(*datos) : ProcedureReturn ""
EndProcedure
DataSection
  Documento_Codigos1252:
  Data.i $20AC,$FFFD,$201A,$192,$201E,$2026,$2020,$2021,$2C6,$2030,$160,$2039,$152,$FFFD,$17D,$FFFD
  Data.i $FFFD,$2018,$2019,$201C,$201D,$2022,$2013,$2014,$2DC,$2122,$161,$203A,$153,$FFFD,$17E,$178
EndDataSection
