; Grafica nativa dibujada por el programa. No requiere PNG, ICO ni fuentes junto al .pb.
UsePNGImageEncoder()
Enumeration 2000
  #IconoPrograma
  #IconoConectado
  #IconoPendiente
  #IconoEscribiendo
  #IconoError
EndEnumeration
Enumeration 3000
  #MenuBandeja
  #BandejaMostrar
  #BandejaNotas
  #BandejaCancelar
  #BandejaDesconectar
  #BandejaCompilar
  #BandejaSalir
EndEnumeration
Procedure.i Estilo_Color(pagina.i)
  Select pagina
    Case 0 : ProcedureReturn RGB(47,104,181)
    Case 1 : ProcedureReturn RGB(112,77,178)
    Case 2 : ProcedureReturn RGB(0,120,115)
    Case 3 : ProcedureReturn RGB(145,90,20)
    Default : ProcedureReturn RGB(81,99,124)
  EndSelect
EndProcedure
Procedure.s Estilo_Titulo(pagina.i)
  ProcedureReturn StringField("CONEXIÓN|NOTAS USB|PANTALLA|WIFI Y LUZ|DIAGNÓSTICO|AYUDA VPN",pagina+1,"|")
EndProcedure
Procedure Estilo_Icono(imagen.i,tamano.i,color.i)
  Protected s.d=tamano/64.0,i.i,anteriorX.i,anteriorY.i,x.i,y.i,angulo.d
  If Not CreateImage(imagen,tamano,tamano,32,#PB_Image_Transparent) : ProcedureReturn : EndIf
  If Not StartDrawing(ImageOutput(imagen)) : ProcedureReturn : EndIf
  DrawingMode(#PB_2DDrawing_AllChannels) : RoundBox(2*s,2*s,60*s,60*s,13*s,13*s,RGBA(15,35,57,255))
  RoundBox(8*s,8*s,48*s,48*s,10*s,10*s,color|$FF000000)
  RoundBox(21*s,27*s,22*s,27*s,4*s,4*s,RGBA(245,249,255,255))
  Box(25*s,18*s,14*s,12*s,RGBA(245,249,255,255))
  Box(28*s,20*s,3*s,5*s,RGBA(226,168,75,255)) : Box(34*s,20*s,3*s,5*s,RGBA(226,168,75,255))
  RoundBox(25*s,36*s,14*s,10*s,2*s,2*s,RGBA(18,54,76,255))
  For i=0 To 24
    angulo=(210+i*5)*#PI/180 : x=32*s+Cos(angulo)*20*s : y=27*s+Sin(angulo)*20*s
    If i>0 : LineXY(anteriorX,anteriorY,x,y,RGBA(220,247,247,255)) : EndIf
    anteriorX=x : anteriorY=y
  Next
  StopDrawing()
EndProcedure
Procedure Estilo_Iniciar(*obj.AplicacionEstado)
  Protected info.i,icono.i,mascara.i
  Estilo_Icono(#IconoPrograma,64,RGB(34,113,139)) : Estilo_Icono(#IconoConectado,32,RGB(0,133,117))
  Estilo_Icono(#IconoPendiente,32,RGB(180,123,23)) : Estilo_Icono(#IconoEscribiendo,32,RGB(112,77,178)) : Estilo_Icono(#IconoError,32,RGB(176,63,69))
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    Protected datosIcono.ICONINFO
    datosIcono\fIcon=1 : datosIcono\hbmColor=ImageID(#IconoPrograma) : datosIcono\hbmMask=CreateBitmap_(64,64,1,1,0)
    icono=CreateIconIndirect_(@datosIcono) : DeleteObject_(datosIcono\hbmMask)
    If icono : SendMessage_(WindowID(#Ventana),#WM_SETICON,#ICON_BIG,icono) : SendMessage_(WindowID(#Ventana),#WM_SETICON,#ICON_SMALL,icono) : *obj\iconoVentana=icono : EndIf
  CompilerEndIf
  If CreatePopupMenu(#MenuBandeja)
    MenuItem(#BandejaMostrar,"Mostrar T-Dongle") : MenuItem(#BandejaNotas,"Abrir notas USB") : MenuBar()
    MenuItem(#BandejaCancelar,"Cancelar texto pendiente") : MenuItem(#BandejaDesconectar,"Desconectar control") : MenuBar()
    CompilerIf #PB_Compiler_OS=#PB_OS_Windows : MenuItem(#BandejaCompilar,"Crear EXE con icono…") : MenuBar() : CompilerEndIf
    MenuItem(#BandejaSalir,"Salir")
    If AddSysTrayIcon(0,WindowID(#Ventana),ImageID(#IconoPrograma)) : *obj\bandeja=1 : SysTrayIconMenu(0,MenuID(#MenuBandeja)) : SysTrayIconToolTip(0,"T-Dongle "+#TD_VERSION+" · sin conexión") : EndIf
  EndIf
EndProcedure
Procedure Estilo_Bandeja(*obj.AplicacionEstado)
  Protected imagen.i=#IconoPrograma,estado.i=0,texto.s="T-Dongle "+#TD_VERSION+" · sin conexión"
  If Not *obj\bandeja : ProcedureReturn : EndIf
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    DisableMenuItem(#MenuBandeja,#BandejaCompilar,Bool(*obj\colaTexto<>"" Or *obj\sesion\pendiente Or (*obj\contenido\fase>=1 And *obj\contenido\fase<=3)))
  CompilerEndIf
  If *obj\sesion\seguro\vinculada : imagen=#IconoConectado : estado=1 : texto="T-Dongle · vinculado" : EndIf
  Select TD1_ValorEstado(@*obj\indiceEstado,"HID_ESTADO")
    Case "ESPERA_BOOT" : If *obj\colaTexto<>"" : imagen=#IconoPendiente : estado=2 : texto="Documento preparado · coloca el destino y pulsa BOOT" : EndIf
    Case "ESCRIBIENDO" : If *obj\colaTexto<>"" : imagen=#IconoEscribiendo : estado=3 : texto="Escribiendo por USB · BOOT cancela" : EndIf
  EndSelect
  If *obj\sesion\seguro\vinculada And Val(TD1_ValorEstado(@*obj\indiceEstado,"ETAPA"))>=5 : imagen=#IconoError : estado=4 : texto="T-Dongle · protección térmica" : EndIf
  If estado<>*obj\estadoIcono : ChangeSysTrayIcon(0,ImageID(imagen)) : *obj\estadoIcono=estado : EndIf
  SysTrayIconToolTip(0,texto)
EndProcedure
Procedure.b Estilo_ExportarIcono(ruta.s)
  Protected i.i,f.i,offset.i,n.i,imagen.i,*png
  Dim tamanos.i(3) : Dim datos.i(3) : Dim cantidades.i(3)
  tamanos(0)=16 : tamanos(1)=32 : tamanos(2)=64 : tamanos(3)=256
  For i=0 To 3
    imagen=2200+i : Estilo_Icono(imagen,tamanos(i),RGB(34,113,139))
    datos(i)=EncodeImage(imagen,#PB_ImagePlugin_PNG)
    If Not datos(i) : Break : EndIf
    cantidades(i)=MemorySize(datos(i))
  Next
  If i=4
    f=CreateFile(#PB_Any,ruta)
    If f
      WriteWord(f,0) : WriteWord(f,1) : WriteWord(f,4) : offset=6+16*4
      For i=0 To 3
        WriteByte(f,tamanos(i)&255) : WriteByte(f,tamanos(i)&255) : WriteByte(f,0) : WriteByte(f,0)
        WriteWord(f,1) : WriteWord(f,32) : WriteLong(f,cantidades(i)) : WriteLong(f,offset) : offset+cantidades(i)
      Next
      For i=0 To 3 : WriteData(f,datos(i),cantidades(i)) : Next
      CloseFile(f)
    EndIf
  EndIf
  For i=0 To 3 : If datos(i) : FreeMemory(datos(i)) : EndIf : If IsImage(2200+i) : FreeImage(2200+i) : EndIf : Next
  ProcedureReturn Bool(f<>0)
EndProcedure
Procedure Estilo_Compilar()
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    Protected compilador.s=#PB_Compiler_Home+"Compilers\pbcompilerc.exe",ruta.s,icono.s=GetTemporaryDirectory()+"TDongle.ico",parametros.s
    If FileSize(compilador)<0 : compilador=#PB_Compiler_Home+"Compilers\pbcompiler.exe" : EndIf
    If FileSize(compilador)<0 Or FileSize(#FUENTE_CLIENTE)<0 : MessageRequester("Crear ejecutable","Se necesita la instalación PureBasic y el fuente .pb en su ubicación de compilación.") : ProcedureReturn : EndIf
    ruta=SaveFileRequester("Crear EXE Windows con icono","TDongle.exe","Programa Windows|*.exe",0) : If ruta="" : ProcedureReturn : EndIf
    If LCase(ruta)=LCase(ProgramFilename()) : MessageRequester("Crear ejecutable","Elige otro nombre: este ejecutable está en uso.") : ProcedureReturn : EndIf
    If Not Estilo_ExportarIcono(icono) : MessageRequester("Crear ejecutable","No se pudo preparar el icono temporal.") : ProcedureReturn : EndIf
    parametros=Chr(34)+#FUENTE_CLIENTE+Chr(34)+" /THREAD /USER /XP /ICON "+Chr(34)+icono+Chr(34)+" /OUTPUT "+Chr(34)+ruta+Chr(34)
    RunProgram(compilador,parametros,GetPathPart(#FUENTE_CLIENTE))
  CompilerElse
    MessageRequester("Crear ejecutable","El icono de ventana y bandeja se genera sin archivos externos. Para EXE con icono utiliza la opción correspondiente desde PureBasic para Windows.")
  CompilerEndIf
EndProcedure
