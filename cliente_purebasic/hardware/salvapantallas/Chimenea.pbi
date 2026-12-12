; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure Historia_Casa()
  Protected x.i,y.i
  For y=0 To 59
    Box(0,y,160,1,RGB(63+y/2,36+y/3,37+y/4))
  Next
  Box(0,51,160,9,RGB(99,60,37))
  For x=0 To 159 Step 20 : LineXY(x,51,x-5,59,RGB(70,40,28)) : Next
  ; Alfombra, ventana con noche azul, cuadro y repisa.
  Ellipse(80,57,38,3,RGB(152,64,55))
  Box(7,7,28,30,RGB(158,109,66)) : Box(9,9,24,26,RGB(19,42,72))
  Circle(25,15,4,RGB(226,223,174)) : Circle(27,13,3,RGB(19,42,72))
  Plot(13,13,RGB(249,231,173)) : Plot(17,21,RGB(249,231,173))
  Box(20,9,2,26,RGB(158,109,66)) : Box(9,21,24,2,RGB(158,109,66))
  Box(127,10,23,17,RGB(168,111,63)) : Box(129,12,19,13,RGB(88,120,105))
  Circle(141,16,3,RGB(241,203,106)) : LineXY(130,24,138,16,RGB(48,76,62)) : LineXY(138,16,147,24,RGB(48,76,62))
  ; Chimenea de ladrillo, hogar oscuro y troncos.
  Box(40,11,80,40,RGB(117,67,50))
  For y=12 To 48 Step 6
    LineXY(41,y,118,y,RGB(65,42,37))
    For x=42+(y%12)/2 To 118 Step 12 : LineXY(x,y,x,y+5,RGB(65,42,37)) : Next
  Next
  Box(48,16,64,34,RGB(34,20,20)) : Box(52,19,56,28,RGB(48,24,17))
  Box(53,45,54,4,RGB(88,39,23))
  LineXY(57,47,94,44,RGB(167,82,37)) : LineXY(66,44,103,48,RGB(149,67,32))
  Box(38,9,84,4,RGB(190,122,75)) : Box(38,13,84,2,RGB(94,49,32))
  Box(37,50,86,3,RGB(155,104,75))
  ; Velas y pequenas plantas fuera de la zona animada.
  Box(45,4,4,5,RGB(236,196,135)) : Plot(47,2,RGB(255,201,56))
  Box(108,5,5,4,RGB(236,196,135)) : Plot(110,3,RGB(255,201,56))
  Box(132,43,12,8,RGB(171,93,57)) : Ellipse(138,39,4,7,RGB(85,145,78)) : Ellipse(133,40,5,3,RGB(71,122,66))
EndProcedure
