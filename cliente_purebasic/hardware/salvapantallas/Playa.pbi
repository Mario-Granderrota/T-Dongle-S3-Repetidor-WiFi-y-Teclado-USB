; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure Historia_Costa()
  Protected x.i,y.i
  For y=0 To 25 : Box(0,y,160,1,RGB(48+y*3,136+y*3,193+y*2)) : Next
  Circle(119,11,8,RGB(255,226,115)) : Circle(119,11,6,RGB(255,241,170))
  Ellipse(38,8,11,3,RGB(225,243,235)) : Ellipse(44,6,8,4,RGB(225,243,235)) : Ellipse(53,9,10,3,RGB(225,243,235))
  Ellipse(83,15,10,2,RGB(210,233,229)) : Ellipse(87,13,6,3,RGB(210,233,229))
  For y=25 To 47 : Box(0,y,160,1,RGB(26+(y-25)*2,109+(y-25)*3,151+(y-25)*2)) : Next
  For y=48 To 59 : Box(0,y,160,1,RGB(211+(y-48)*2,183+(y-48)*2,126+(y-48))) : Next
  For x=0 To 159 Step 7 : Plot(x,50+(x*3)%9,RGB(188,151,100)) : Next
  ; Palmera a la izquierda; sombrilla a la derecha, fuera del oleaje.
  For y=17 To 56 : Box(20-(y-17)/8,y,3,1,RGB(126,84,48)) : Next
  Ellipse(12,17,9,3,RGB(36,121,73)) : Ellipse(25,15,10,3,RGB(29,109,68))
  Ellipse(16,11,5,8,RGB(48,146,78)) : Ellipse(26,10,4,7,RGB(54,154,84))
  Circle(21,17,2,RGB(116,76,39))
  Box(139,36,1,20,RGB(99,87,68))
  For y=29 To 37
    x=(y-28)*2 : If x>16 : x=16 : EndIf
    Box(139-x,y,x*2+1,1,RGB(224,78,69))
    Box(139-x/3,y,x*2/3+1,1,RGB(249,224,172))
  Next
  Box(128,55,23,2,RGB(212,94,79)) : Box(131,57,17,2,RGB(232,202,131))
  ; Conchas.
  Ellipse(48,55,3,2,RGB(250,229,199)) : Ellipse(106,57,2,1,RGB(249,230,194))
EndProcedure
