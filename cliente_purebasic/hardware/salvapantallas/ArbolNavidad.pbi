; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure.s Imagen_Arbol(*obj.ContenidoPantalla)
  Protected y.i,mitad.i,i.i
  *obj\preparado=0
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : ProcedureReturn "No se pudo dibujar el árbol." : EndIf
  Box(0,0,#TFT_ANCHO,#TFT_ALTO,RGB(3,8,20))
  For y=10 To 48
    mitad=(y-8)*3/5
    If y>=24 : mitad=(y-17)*4/5 : EndIf
    If y>=37 : mitad=(y-27)*5/4 : EndIf
    Box(79-mitad,y,mitad*2+1,1,RGB(10,115+(y%5)*8,50))
  Next
  Box(76,49,7,8,RGB(130,70,30))
  Box(78,3,3,7,RGB(255,230,30)) : Box(76,5,7,3,RGB(255,230,30))
  For i=0 To 18 : Plot((i*37+11)%160,(i*17+2)%58,RGB(130,150,180)) : Next
  Box(79,15,3,3,RGB(255,255,0)) : Box(70,25,3,3,RGB(255,0,0)) : Box(87,27,3,3,RGB(0,255,255))
  Box(62,39,3,3,RGB(255,255,255)) : Box(79,40,3,3,RGB(255,255,0)) : Box(96,39,3,3,RGB(255,0,0))
  StopDrawing() : *obj\tipo="A"
  If Not Imagen_Convertir(*obj) : ProcedureReturn "No se pudo convertir el árbol." : EndIf
  ProcedureReturn ""
EndProcedure
