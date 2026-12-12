; Superpone el primer fotograma a la vista ampliada, nunca al fondo transmitido.
Procedure Historia_VistaFamilia(*datos,*fin)
  Protected x.i,y.i,n.i,v.i
  If Not StartDrawing(ImageOutput(#ImagenAmpliada)) : ProcedureReturn : EndIf
  While *datos+8<=*fin
    x=PeekU(*datos) : y=PeekU(*datos+2) : n=PeekU(*datos+4) : v=PeekU(*datos+6)
    If n=0 Or x>=160 Or y>=60 Or n>160-x : Break : EndIf
    Box(x*3,y*3,n*3,3,RGB(((v>>11)&31)*255/31,((v>>5)&63)*255/63,(v&31)*255/31))
    *datos+8
  Wend
  StopDrawing()
EndProcedure
; El ojo ocupa toda su region; RGB565 plano resulta mas compacto que RLE.
Procedure Historia_VistaOjo(*datos,*fin)
  Protected x.i,y.i,v.i
  If *fin-*datos<>19200 : ProcedureReturn : EndIf
  If Not StartDrawing(ImageOutput(#ImagenAmpliada)) : ProcedureReturn : EndIf
  For y=0 To 59
    For x=0 To 159
      v=PeekU(*datos) : *datos+2
      Box(x*3,y*3,3,3,RGB(((v>>11)&31)*255/31,((v>>5)&63)*255/63,(v&31)*255/31))
    Next
  Next
  StopDrawing()
EndProcedure
; Recursos generados por generar_vistas.cpp desde los algoritmos de produccion.
DataSection
  VistaFamilia:
  IncludeBinary "recursos/VistaFamilia.rgb565"
  VistaFamiliaFin:
  VistaOjo:
  IncludeBinary "recursos/VistaOjo.rgb565"
  VistaOjoFin:
EndDataSection
