; Adaptador grafico: rasterizar una vez en el PC; el ESP32 solo recibe RGB565.
Enumeration 1000
  #ImagenContenido
  #ImagenAmpliada
  #ImagenCarga
  #FuenteContenido
  #FuenteInterfaz
  #FuenteEditor
EndEnumeration
UsePNGImageDecoder()
UseJPEGImageDecoder()
Procedure.b Imagen_Iniciar()
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    LoadFont(#FuenteContenido,"Consolas",6)
  CompilerElse
    LoadFont(#FuenteContenido,"DejaVu Sans Mono",6)
  CompilerEndIf
  ProcedureReturn Bool(CreateImage(#ImagenContenido,#TFT_ANCHO,#TFT_ALTO,24))
EndProcedure
Procedure.b Imagen_Convertir(*obj.ContenidoPantalla)
  Protected x.i,y.i,p.i,v.i
  *obj\preparado=0
  If Not IsImage(#ImagenContenido) : ProcedureReturn #False : EndIf
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : ProcedureReturn #False : EndIf
  For y=0 To #TFT_ALTO-1
    For x=0 To #TFT_ANCHO-1
      v=Contenido_RGB565(Point(x,y)) : p=(y*#TFT_ANCHO+x)*2
      *obj\datos[p]=v>>8 : *obj\datos[p+1]=v&255
    Next
  Next
  StopDrawing()
  If Not CopyImage(#ImagenContenido,#ImagenAmpliada) : ProcedureReturn #False : EndIf
  If Not ResizeImage(#ImagenAmpliada,#TFT_ANCHO*3,#TFT_ALTO*3,#PB_Image_Raw) : ProcedureReturn #False : EndIf
  *obj\preparado=1 : ProcedureReturn #True
EndProcedure
Procedure.s Imagen_Mensaje(*obj.ContenidoPantalla,texto.s,tamano.i=12,x.i=2,inicioY.i=2)
  Protected i.i,c.s,linea.s,y.i=inicioY,alto.i
  *obj\preparado=0
  If tamano<6 Or tamano>30 Or x<0 Or x>=#TFT_ANCHO Or y<0 Or y>=#TFT_ALTO : ProcedureReturn "Posición o tamaño fuera de rango." : EndIf
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    If Not LoadFont(#FuenteContenido,"Segoe UI",tamano,#PB_Font_Bold) : ProcedureReturn "No se pudo cargar la fuente." : EndIf
  CompilerElse
    If Not LoadFont(#FuenteContenido,"DejaVu Sans",tamano,#PB_Font_Bold) : ProcedureReturn "No se pudo cargar la fuente." : EndIf
  CompilerEndIf
  If Not IsImage(#ImagenContenido) : ProcedureReturn "Vista previa no disponible." : EndIf
  texto=ReplaceString(texto,#CRLF$,#LF$)
  If Len(texto)<1 Or Len(texto)>120 : ProcedureReturn "Escribe entre 1 y 120 caracteres." : EndIf
  For i=1 To Len(texto)
    c=Mid(texto,i,1)
    If (Asc(c)<32 And c<>#LF$) Or Asc(c)=127 : ProcedureReturn "El mensaje contiene un carácter de control." : EndIf
  Next
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : ProcedureReturn "No se pudo preparar la vista previa." : EndIf
  Box(0,0,#TFT_ANCHO,#TFT_ALTO,RGB(0,0,0))
  If IsFont(#FuenteContenido) : DrawingFont(FontID(#FuenteContenido)) : EndIf
  alto=TextHeight("Ág") : If alto<1 : alto=10 : EndIf
  For i=1 To Len(texto)
    c=Mid(texto,i,1)
    If c=#LF$ Or TextWidth(linea+c)>#TFT_ANCHO-x
      If y+alto>#TFT_ALTO : StopDrawing() : ProcedureReturn "El texto no cabe. Acórtalo o reduce los saltos de línea." : EndIf
      DrawText(x,y,linea,RGB(255,255,255),RGB(0,0,0)) : y+alto : linea=""
    EndIf
    If c<>#LF$
      If TextWidth(c)>#TFT_ANCHO-x : StopDrawing() : ProcedureReturn "El carácter no cabe en la posición X elegida." : EndIf
      linea+c
    EndIf
  Next
  If y+alto>#TFT_ALTO : StopDrawing() : ProcedureReturn "El texto no cabe en la pantalla." : EndIf
  DrawText(x,y,linea,RGB(255,255,255),RGB(0,0,0)) : StopDrawing()
  *obj\tipo="T"
  If Not Imagen_Convertir(*obj) : ProcedureReturn "No se pudo convertir el mensaje." : EndIf
  ProcedureReturn ""
EndProcedure
Procedure.s Imagen_Cargar(*obj.ContenidoPantalla,ruta.s)
  Protected w.i,h.i,nw.i,nh.i,factor.d
  *obj\preparado=0
  If Not IsImage(#ImagenContenido) : ProcedureReturn "Vista previa no disponible." : EndIf
  If FileSize(ruta)<1 Or FileSize(ruta)>5*1024*1024 : ProcedureReturn "Selecciona una imagen de hasta 5 MB." : EndIf
  If Not LoadImage(#ImagenCarga,ruta) : ProcedureReturn "No se pudo abrir la imagen (PNG, JPEG o BMP)." : EndIf
  w=ImageWidth(#ImagenCarga) : h=ImageHeight(#ImagenCarga)
  If w<1 Or h<1 Or w>4096 Or h>4096 : FreeImage(#ImagenCarga) : ProcedureReturn "La imagen debe medir como máximo 4096 × 4096 píxeles." : EndIf
  factor=#TFT_ANCHO/w : If #TFT_ALTO/h<factor : factor=#TFT_ALTO/h : EndIf
  nw=Int(w*factor) : nh=Int(h*factor) : If nw<1 : nw=1 : EndIf : If nh<1 : nh=1 : EndIf
  If Not ResizeImage(#ImagenCarga,nw,nh,#PB_Image_Smooth) : FreeImage(#ImagenCarga) : ProcedureReturn "No se pudo reducir la imagen." : EndIf
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : FreeImage(#ImagenCarga) : ProcedureReturn "No se pudo dibujar la imagen." : EndIf
  Box(0,0,#TFT_ANCHO,#TFT_ALTO,RGB(0,0,0))
  DrawImage(ImageID(#ImagenCarga),(#TFT_ANCHO-nw)/2,(#TFT_ALTO-nh)/2)
  StopDrawing() : FreeImage(#ImagenCarga) : *obj\tipo="I"
  If Not Imagen_Convertir(*obj) : ProcedureReturn "No se pudo convertir la imagen." : EndIf
  ProcedureReturn ""
EndProcedure

