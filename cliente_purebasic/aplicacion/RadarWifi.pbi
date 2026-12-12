; Se representan muestras reales. El porcentaje RSSI es solo orientativo.
Procedure.i Radar_Calidad(rssi.i)
  If rssi<=-100 : ProcedureReturn 0 : EndIf
  If rssi>=-50 : ProcedureReturn 100 : EndIf
  ProcedureReturn (rssi+100)*2
EndProcedure
Procedure.i Radar_Valor(*obj.AplicacionEstado)
  Protected r.i,v.i=-1,cliente.i
  If Not *obj\sesion\seguro\vinculada Or Not *obj\ultimaMuestra Or ElapsedMilliseconds()-*obj\ultimaMuestra>=6000 : ProcedureReturn -1 : EndIf
  If TD1_ValorEstado(@*obj\indiceEstado,"WIFI")="1"
    r=Val(TD1_ValorEstado(@*obj\indiceEstado,"RSSI_ORIGEN"))
    If r>-127 And r<0 : v=Radar_Calidad(r) : EndIf
  EndIf
  If TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1"
    r=Val(TD1_ValorEstado(@*obj\indiceEstado,"RSSI_CLIENTE"))
    If r>-127 And r<0
      cliente=Radar_Calidad(r) : If v<0 Or cliente<v : v=cliente : EndIf
    EndIf
  EndIf
  ProcedureReturn v
EndProcedure
Procedure Radar_Dibujar(*obj.AplicacionEstado)
  Protected w.i=GadgetWidth(#Radar),h.i=GadgetHeight(#Radar),valor.i=Radar_Valor(*obj),i.i,x.i,y.i,px.i,py.i,j.i,radio.i,r.i,color.i
  Protected angulo.d,texto.s,actual.b,baseX.i,anchoGrafica.i,anterior.i,actualGrafica.i
  actual=Bool(*obj\sesion\seguro\vinculada And *obj\ultimaMuestra And ElapsedMilliseconds()-*obj\ultimaMuestra<6000)
  If ElapsedMilliseconds()-*obj\ultimaSenal>=2000 Or *obj\numeroSenales=0
    *obj\ultimaSenal=ElapsedMilliseconds() : *obj\senales[*obj\posicionSenal]=valor
    *obj\posicionSenal=(*obj\posicionSenal+1)%60 : If *obj\numeroSenales<60 : *obj\numeroSenales+1 : EndIf
  EndIf
  If Not StartDrawing(CanvasOutput(#Radar)) : ProcedureReturn : EndIf
  Box(0,0,w,h,RGB(15,35,57)) : DrawingMode(#PB_2DDrawing_Transparent)
  DrawingFont(FontID(#FuenteInterfaz))
  DrawText(12,8,"Cobertura del repetidor",RGB(239,247,255))
  For r=1 To 3
    radio=r*18
    For j=0 To 36
      angulo=(180+j*5)*#PI/180 : x=90+Cos(angulo)*radio : y=100+Sin(angulo)*radio
      If j>0 : LineXY(px,py,x,y,RGB(52,87,111)) : EndIf
      px=x : py=y
    Next
  Next
  color=RGB(62,211,175) : If valor<45 : color=RGB(242,179,73) : EndIf
  If valor>=0
    angulo=(180+valor*1.8)*#PI/180 : LineXY(90,100,90+Cos(angulo)*52,100+Sin(angulo)*52,color) : Circle(90,100,3,color)
    texto="Enlace crítico: "+Str(valor)+" %"
  Else : texto="Sin muestra vigente" : EndIf
  DrawText(12,116,texto,RGB(230,239,247))
  If actual
    If TD1_ValorEstado(@*obj\indiceEstado,"TX_OK")="1"
      texto="TX: "+StrD(Val(TD1_ValorEstado(@*obj\indiceEstado,"TX4"))/4.0,2)+" dBm / máx. "+StrD(Val(TD1_ValorEstado(@*obj\indiceEstado,"TX4_USUARIO"))/4.0,2)+" dBm"
    Else : texto="TX: sin lectura válida" : EndIf
    DrawText(186,8,texto,RGB(62,211,175))
    If TD1_ValorEstado(@*obj\indiceEstado,"WIFI")="1" : texto="Router → dongle: "+TD1_ValorEstado(@*obj\indiceEstado,"RSSI_ORIGEN")+" dBm" : Else : texto="Router → dongle: sin enlace" : EndIf
    DrawText(186,36,texto,RGB(225,237,247))
    If TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE_OK")="1" And TD1_ValorEstado(@*obj\indiceEstado,"CLIENTE")="1" : texto="Cliente AP → dongle: "+TD1_ValorEstado(@*obj\indiceEstado,"RSSI_CLIENTE")+" dBm" : Else : texto="Cliente AP: sin asociación/muestra" : EndIf
    DrawText(186,60,texto,RGB(225,237,247))
    texto="Canal "+TD1_ValorEstado(@*obj\indiceEstado,"RADIO_CANAL")+" · control "+StringField("LAN|AP",Val(TD1_ValorEstado(@*obj\indiceEstado,"CONTROL_AP"))+1,"|")+" · TX auto"
    DrawText(186,84,texto,RGB(225,237,247))
  Else
    If *obj\reconectando : texto="Recuperando control; historial conservado." : Else : texto="Vincula para medir desde el T-Dongle." : EndIf
    DrawText(186,50,texto,RGB(225,237,247))
  EndIf
  If *obj\enlace\error=0 And *obj\enlace\numero=1
    texto="PC: "+Str(*obj\enlace\calidad)+" % (Windows)"
  ElseIf *obj\enlace\error=5
    texto="PC: BSSID no disponible (ruta TCP sí)"
  Else : texto="PC: consulta local no disponible" : EndIf
  DrawText(186,116,texto,RGB(177,197,212))
  baseX=w-230 : anchoGrafica=214
  DrawText(baseX,8,"Últimos 2 min",RGB(177,197,212))
  For i=1 To *obj\numeroSenales-1
    anterior=*obj\senales[(*obj\posicionSenal-*obj\numeroSenales+i-1+60)%60]
    actualGrafica=*obj\senales[(*obj\posicionSenal-*obj\numeroSenales+i+60)%60]
    If anterior>=0 And actualGrafica>=0
      px=baseX+(i-1)*anchoGrafica/59 : x=baseX+i*anchoGrafica/59
      LineXY(px,101-anterior*0.6,x,101-actualGrafica*0.6,RGB(62,211,175))
    EndIf
  Next
  DrawText(baseX,116,"Orientativo, no metros",RGB(177,197,212))
  StopDrawing()
EndProcedure
