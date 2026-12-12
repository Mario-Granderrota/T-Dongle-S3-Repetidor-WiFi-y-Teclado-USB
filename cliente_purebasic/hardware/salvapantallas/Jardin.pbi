; Fondo de la escena. El ESP32 anima localmente las partes moviles.
Procedure Historia_Flores()
  Protected x.i,y.i,i.i,alto.i
  For y=0 To 36 : Box(0,y,160,1,RGB(74+y*3,151+y*2,190+y)) : Next
  Ellipse(15,33,40,12,RGB(116,169,94)) : Ellipse(139,34,40,13,RGB(101,158,91))
  Box(0,38,160,22,RGB(70,127,68))
  For y=44 To 59 : Box(0,y,160,1,RGB(73+y/2,123+y/3,62+y/5)) : Next
  Circle(143,9,7,RGB(255,231,130))
  For i=0 To 3
    Select i
      Case 0 : x=39 : alto=31
      Case 1 : x=64 : alto=22
      Case 2 : x=91 : alto=32
      Case 3 : x=119 : alto=25
    EndSelect
    Box(x,alto,2,53-alto,RGB(40,107,55))
    Ellipse(x-5,45,6,3,RGB(49,143,66)) : Ellipse(x+6,40,7,3,RGB(65,156,76))
  Next
  For x=7 To 150 Step 17
    Box(x,51,1,5,RGB(35,108,57)) : Circle(x,50,2,RGB(249,224,145)) : Plot(x,50,RGB(228,147,60))
  Next
  For x=2 To 158 Step 11 : LineXY(x,59,x+2,54,RGB(82,161,78)) : Next
EndProcedure
