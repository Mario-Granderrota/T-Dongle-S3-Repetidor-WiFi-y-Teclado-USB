; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure Historia_Padre(x.i,pie.i)
  Protected y.i,arriba.i=pie-37,ancho.i,piel.i=RGB(234,177,128),pelo.i=RGB(76,51,40),ropa.i=RGB(59,101,158),pantalon.i=RGB(48,64,89)
  ; Cabeza ovalada, cuello visible y hombros progresivos, sin bloque rectangular.
  Ellipse(x,arriba+5,5,6,piel)
  Box(x-4,arriba,9,3,pelo) : Plot(x-5,arriba+3,pelo) : Plot(x+5,arriba+3,pelo)
  Plot(x-2,arriba+5,RGB(50,37,35)) : Plot(x+2,arriba+5,RGB(50,37,35))
  Box(x-1,arriba+8,3,1,RGB(157,83,70))
  Box(x-2,arriba+10,5,4,piel)
  For y=arriba+13 To arriba+25
    ancho=5 : If y=arriba+13 : ancho=3 : ElseIf y=arriba+14 Or y>=arriba+23 : ancho=4 : EndIf
    Box(x-ancho,y,ancho*2+1,1,ropa)
  Next
  LineXY(x-2,arriba+13,x,arriba+15,RGB(38,74,125)) : LineXY(x+2,arriba+13,x,arriba+15,RGB(38,74,125))
  LineXY(x-5,arriba+15,x-7,arriba+24,ropa) : LineXY(x+5,arriba+15,x+7,arriba+24,ropa)
  Circle(x-7,arriba+25,1,piel) : Circle(x+7,arriba+25,1,piel)
  Box(x-4,arriba+26,4,11,pantalon) : Box(x+1,arriba+26,4,11,pantalon)
  Box(x-5,pie,5,2,RGB(54,46,51)) : Box(x+1,pie,5,2,RGB(54,46,51))
EndProcedure

Procedure Historia_Madre(x.i,pie.i)
  Protected y.i,arriba.i=pie-34,ancho.i,piel.i=RGB(244,193,146),pelo.i=RGB(86,50,31),ropa.i=RGB(185,81,104)
  Ellipse(x,arriba+8,5,8,pelo)
  Ellipse(x,arriba+5,4,6,piel)
  Box(x-4,arriba,9,2,pelo) : Box(x-5,arriba+3,2,12,pelo) : Box(x+4,arriba+3,2,12,pelo)
  Plot(x-2,arriba+5,RGB(50,37,35)) : Plot(x+2,arriba+5,RGB(50,37,35))
  Box(x-1,arriba+8,3,1,RGB(157,83,70))
  Box(x-1,arriba+10,3,4,piel)
  For y=arriba+13 To arriba+25
    ancho=3 : If y>=arriba+22 : ancho=3+(y-arriba-22)/2 : ElseIf y=arriba+14 : ancho=4 : EndIf
    Box(x-ancho,y,ancho*2+1,1,ropa)
  Next
  Box(x-3,arriba+21,7,1,RGB(128,49,80))
  LineXY(x-4,arriba+14,x-6,arriba+22,piel) : LineXY(x+4,arriba+14,x+6,arriba+22,piel)
  Box(x-3,arriba+26,2,8,piel) : Box(x+2,arriba+26,2,8,piel)
  Box(x-4,pie,4,2,RGB(54,46,51)) : Box(x+1,pie,4,2,RGB(54,46,51))
EndProcedure

Procedure Historia_Hogar()
  Protected x.i,y.i
  For y=0 To 59 : Box(0,y,160,1,RGB(108+y,172+y/2,200-y)) : Next
  Circle(139,9,6,RGB(255,232,140))
  Ellipse(28,38,41,15,RGB(99,153,95)) : Ellipse(129,37,43,16,RGB(85,143,88))
  Box(0,43,160,17,RGB(117,171,91)) : Box(0,54,160,6,RGB(140,184,103))
  ; Casita, camino y flores al fondo.
  Box(6,19,31,25,RGB(222,181,125))
  For y=10 To 20 : x=(y-9)*2 : Box(21-x,y,x*2+1,1,RGB(155,82,57)) : Next
  Box(10,27,9,9,RGB(91,138,169)) : Box(14,27,1,9,RGB(250,224,176)) : Box(10,31,9,1,RGB(250,224,176))
  Box(24,30,9,14,RGB(119,75,47))
  For x=4 To 155 Step 13 : Plot(x,57,RGB(245,207,77)) : Plot(x+1,56,RGB(248,218,123)) : Next
  ; Los padres permanecen en el fondo; las dos hijas y el gato son actores del ESP32.
  Historia_Padre(49,50)
  Historia_Madre(70,50)
  ; Corazon dibujado en la pared de la casa y un sendero para el gato.
  Ellipse(24,54,20,3,RGB(183,167,119))
  Plot(15,39,RGB(248,133,139)) : Plot(17,39,RGB(248,133,139)) : Plot(16,40,RGB(248,133,139))
EndProcedure
