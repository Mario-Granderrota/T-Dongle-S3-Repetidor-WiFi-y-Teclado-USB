; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure Historia_Cafeteria()
  Protected x.i,y.i
  For y=0 To 41 : Box(0,y,160,1,RGB(102+y,83+y,65+y/2)) : Next
  For y=0 To 40 Step 10 : LineXY(0,y,159,y,RGB(99,78,62)) : Next
  For x=0 To 159 Step 20 : LineXY(x,0,x,41,RGB(99,78,62)) : Next
  Box(0,42,160,18,RGB(159,106,65)) : Box(0,42,160,2,RGB(207,155,94))
  For y=51 To 59 Step 7 : LineXY(0,y,159,y,RGB(130,85,54)) : Next
  ; Cafetera de acero, hueco, boquilla y panel.
  Box(47,5,60,44,RGB(40,47,48)) : Box(49,6,56,42,RGB(155,166,164))
  Box(54,18,47,28,RGB(43,54,56)) : Box(58,21,39,24,RGB(68,78,77))
  Box(49,8,56,9,RGB(69,82,83)) : Box(52,9,21,3,RGB(180,193,186))
  Circle(87,13,3,RGB(216,218,206)) : Box(96,12,5,3,RGB(139,53,26))
  Box(71,21,13,7,RGB(171,178,173)) : Box(75,27,5,2,RGB(38,43,42))
  Box(47,46,60,6,RGB(84,91,90))
  For x=50 To 104 Step 6 : LineXY(x,48,x+2,48,RGB(166,169,161)) : Next
  ; Plato y taza, el interior se rellena durante la extraccion.
  Ellipse(77,54,21,4,RGB(238,228,201)) : Ellipse(77,53,17,2,RGB(168,151,121))
  Ellipse(92,45,7,5,RGB(233,224,200)) : Ellipse(92,45,4,2,RGB(68,78,77))
  Box(65,41,24,8,RGB(242,230,209)) : Ellipse(77,48,12,5,RGB(242,230,209))
  Ellipse(77,41,12,3,RGB(248,241,222)) : Ellipse(77,41,11,2,RGB(121,112,97))
  Box(67,44,3,5,RGB(255,249,230))
  ; Bote de granos y cuchara.
  Box(13,21,19,24,RGB(217,180,120)) : Box(11,19,23,4,RGB(64,46,36))
  Box(15,28,15,15,RGB(115,66,34))
  For x=0 To 7 : Ellipse(17+(x*7)%11,30+(x*5)%11,2,1,RGB(160,94,48)) : Next
  Box(16,25,11,6,RGB(244,215,160))
  LineXY(120,51,143,54,RGB(206,218,211)) : Ellipse(119,51,5,2,RGB(217,225,217))
  Ellipse(138,41,4,2,RGB(106,59,31)) : Ellipse(146,44,3,2,RGB(120,70,37))
EndProcedure
