; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure.s Imagen_Belen(*obj.ContenidoPantalla)
  Protected i.i,y.i,x.i,mitad.i
  *obj\preparado=0
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : ProcedureReturn "No se pudo dibujar el Belén." : EndIf
  For y=0 To 59
    Box(0,y,160,1,RGB(5+y/8,9+y/4,31+y/3))
  Next
  For i=0 To 24 : Plot((i*37+12)%160,(i*17+2)%25,RGB(135,160,197)) : Next
  Circle(138,9,5,RGB(226,216,165)) : Circle(140,7,4,RGB(6,10,34))
  ; Colinas y camino nocturno.
  For x=0 To 159
    mitad=x%48-24 : y=33+Abs(mitad)/5 : Box(x,y,1,60-y,RGB(33,30,42))
    mitad=x%36-18 : y=48+Abs(mitad)/9 : Box(x,y,1,60-y,RGB(87,58,43))
  Next
  ; Estrella de Oriente: el centro de 3 x 3 se anima en el ESP32.
  Box(75,3,1,11,RGB(255,215,65)) : Box(70,8,11,1,RGB(255,215,65))
  Box(73,6,5,5,RGB(255,197,35)) : Box(74,7,3,3,RGB(255,255,190))
  ; Portal de madera, techo y luz interior.
  Box(9,25,66,30,RGB(66,40,31)) : Box(14,28,56,24,RGB(132,81,39))
  For y=15 To 27
    mitad=(y-14)*3 : Box(42-mitad,y,mitad*2+1,1,RGB(110+y*3,74+y,33))
  Next
  Box(10,27,4,28,RGB(78,48,31)) : Box(70,27,4,28,RGB(78,48,31))
  ; Jose (izquierda), Maria (derecha), el Nino y su pesebre.
  Circle(25,34,4,RGB(232,180,118)) : Box(21,38,9,14,RGB(82,133,78))
  Box(20,35,3,6,RGB(107,67,37)) : Box(18,33,1,20,RGB(223,160,74))
  Circle(58,35,5,RGB(78,145,226)) : Circle(58,36,3,RGB(242,192,132))
  Box(53,40,11,12,RGB(43,94,186)) : Box(50,45,7,4,RGB(43,94,186))
  Box(35,47,15,4,RGB(210,144,61)) : Box(37,51,2,4,RGB(122,76,38)) : Box(47,51,2,4,RGB(122,76,38))
  Box(37,43,12,4,RGB(255,244,206)) : Circle(39,44,2,RGB(244,189,125))
  StopDrawing() : *obj\tipo="B"
  If Not Imagen_Convertir(*obj) : ProcedureReturn "No se pudo convertir el Belén." : EndIf
  ProcedureReturn ""
EndProcedure
