 ; Interfaz nativa: PanelGadget, controles del sistema y distribucion proporcional.
#NUM_PAGINAS=6
#Ancla_Alto=1
#Ancla_Abajo=2
Procedure Interfaz_Registrar(*obj.AplicacionEstado,gadget.i,pagina.i,anclas.i=0)
  Protected n.i=*obj\numeroControles
  If n>=256 : End 1 : EndIf
  With *obj\disposicion[n]
    \gadget=gadget : \pagina=pagina : \x=GadgetX(gadget) : \y=GadgetY(gadget)
    \ancho=GadgetWidth(gadget) : \alto=GadgetHeight(gadget) : \anclas=anclas
  EndWith
  *obj\numeroControles+1
EndProcedure
Procedure Interfaz_Etiqueta(*obj.AplicacionEstado,pagina.i,x.i,y.i,w.i,h.i,texto.s,anclas.i=0)
  Protected id.i=TextGadget(#PB_Any,x,y,w,h,texto)
  Interfaz_Registrar(*obj,id,pagina,anclas)
  SetGadgetColor(id,#PB_Gadget_FrontColor,RGB(56,68,82))
EndProcedure
Procedure Interfaz_Pagina(*obj.AplicacionEstado,pagina.i)
  If pagina<0 Or pagina>=#NUM_PAGINAS : ProcedureReturn : EndIf
  *obj\paginaUI=pagina : SetGadgetState(#Pestanas,pagina)
EndProcedure
Procedure.i Interfaz_AlturaMinima(pagina.i)
  Select pagina
    Case 0 : ProcedureReturn 485
    Case 1 : ProcedureReturn 450
    Case 2 : ProcedureReturn 514
    Case 3 : ProcedureReturn 462
    Case 4 : ProcedureReturn 550
    Case 5 : ProcedureReturn 500
    Default : ProcedureReturn 550
  EndSelect
EndProcedure
Procedure Interfaz_Redimensionar(*obj.AplicacionEstado)
  Protected w.i=WindowWidth(#Ventana),h.i=WindowHeight(#Ventana),i.i,p.i,cw.i,ch.i,alto.i,dh.i,x.i,y.i,ancho.i
  ResizeGadget(#IconoCabecera,12,10,32,32) : ResizeGadget(#ConexionInfo,54,10,w-438,26)
  ResizeGadget(#Minimizar,w-370,10,166,30) : ResizeGadget(#DetenerTodo,w-194,10,182,30)
  ResizeGadget(#Asociacion,12,44,w-24,22) : ResizeGadget(#Vigencia,12,68,w-24,18)
  ResizeGadget(#Pestanas,10,92,w-20,h-164) : ResizeGadget(#AvisoGlobal,12,h-62,w-24,50)
  cw=GetGadgetAttribute(#Pestanas,#PB_Panel_ItemWidth) : ch=GetGadgetAttribute(#Pestanas,#PB_Panel_ItemHeight)
  If cw<100 : cw=w-30 : EndIf
  If ch<100 : ch=h-200 : EndIf
  For p=0 To #NUM_PAGINAS-1
    ResizeGadget(#ScrollConexion+p,0,0,cw,ch)
    SetGadgetAttribute(#ScrollConexion+p,#PB_ScrollArea_InnerWidth,cw-22)
    alto=Interfaz_AlturaMinima(p) : If ch-4>alto : alto=ch-4 : EndIf
    SetGadgetAttribute(#ScrollConexion+p,#PB_ScrollArea_InnerHeight,alto)
  Next
  cw-22
  For i=0 To *obj\numeroControles-1
    With *obj\disposicion[i]
      alto=Interfaz_AlturaMinima(\pagina) : dh=ch-4-alto : If dh<0 : dh=0 : EndIf
      x=Int(\x*cw/800.0) : ancho=Int(\ancho*cw/800.0) : y=\y : alto=\alto
      If \anclas&#Ancla_Abajo : y+dh : EndIf
      If \anclas&#Ancla_Alto : alto+dh : EndIf
      If \gadget=#ContenidoVista : x=(cw-480)/2 : ancho=480 : alto=180 : EndIf
      ResizeGadget(\gadget,x,y,ancho,alto)
    EndWith
  Next
EndProcedure
Procedure Visualizacion_Iniciar(*obj.AplicacionEstado)
  Protected w.i=940,h.i=660,p.i
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows
    LoadFont(#FuenteInterfaz,"Segoe UI",10) : LoadFont(#FuenteEditor,"Consolas",11)
  CompilerElse
    LoadFont(#FuenteInterfaz,"DejaVu Sans",10) : LoadFont(#FuenteEditor,"DejaVu Sans Mono",11)
  CompilerEndIf
  If IsFont(#FuenteInterfaz) : SetGadgetFont(#PB_Default,FontID(#FuenteInterfaz)) : EndIf
  If ExamineDesktops()
    If DesktopHeight(0)-90<h : h=DesktopHeight(0)-90 : EndIf
    If DesktopWidth(0)-50<w : w=DesktopWidth(0)-50 : EndIf
  EndIf
  If h<500 : h=500 : EndIf
  If w<760 : w=760 : EndIf
  If Not OpenWindow(#Ventana,0,0,w,h,"T-Dongle · "+#TD_VERSION,#PB_Window_SystemMenu|#PB_Window_ScreenCentered|#PB_Window_SizeGadget|#PB_Window_MaximizeGadget|#PB_Window_MinimizeGadget) : End : EndIf
  WindowBounds(#Ventana,760,500,#PB_Ignore,#PB_Ignore) : SetWindowColor(#Ventana,RGB(244,246,249))
  Estilo_Iniciar(*obj)
  ImageGadget(#IconoCabecera,12,10,32,32,ImageID(#IconoConectado))
  TextGadget(#ConexionInfo,54,10,440,26,"T-Dongle · sin conexión")
  ButtonGadget(#Minimizar,562,10,166,30,"Ocultar ventana") : GadgetToolTip(#Minimizar,"Oculta la ventana sin desconectar. Doble clic en el icono junto al reloj para volver. La X cierra el cliente.") : ButtonGadget(#DetenerTodo,740,10,182,30,"Desconectar")
  TextGadget(#Asociacion,12,44,900,22,"Asociación WiFi pendiente")
  TextGadget(#Vigencia,12,68,900,18,"Sin lectura del dispositivo")
  TextGadget(#AvisoGlobal,12,h-62,900,50,"Doble clic BOOT en Inicio: clave de control. Conecta el PC al WiFi del T-Dongle o de su router.",#PB_Text_Border)
  PanelGadget(#Pestanas,10,92,w-20,h-164)
  For p=0 To #NUM_PAGINAS-1 : Estilo_Icono(2300+p,16,Estilo_Color(p)) : Next

  AddGadgetItem(#Pestanas,-1,"Conexión",ImageID(2300))
  ScrollAreaGadget(#ScrollConexion,0,0,800,450,800,450,16,#PB_ScrollArea_Flat)
  StringGadget(#RedPC,12,10,776,24,"WiFi del PC: consultando…",#PB_String_ReadOnly) : Interfaz_Registrar(*obj,#RedPC,0)
  StringGadget(#RedOrigen,12,40,776,24,"Router de origen: pendiente",#PB_String_ReadOnly) : Interfaz_Registrar(*obj,#RedOrigen,0)
  StringGadget(#RedEmitida,12,70,776,24,"Red emitida: pendiente",#PB_String_ReadOnly) : Interfaz_Registrar(*obj,#RedEmitida,0)
  TextGadget(#EnlaceInfo,12,102,776,48,"La cobertura del T-Dongle se obtiene desde el dispositivo; el BSSID del PC requiere permiso de Windows.") : Interfaz_Registrar(*obj,#EnlaceInfo,0)
  Interfaz_Etiqueta(*obj,0,12,156,170,20,"Clave de control")
  Interfaz_Etiqueta(*obj,0,204,156,184,20,"IP del T-Dongle")
  CheckBoxGadget(#ConexionDirecta,396,152,392,24,"Usar IP indicada (sin buscar)") : Interfaz_Registrar(*obj,#ConexionDirecta,0)
  GadgetToolTip(#ConexionDirecta,"Omite UDP. Las IP LAN explícitas también se prueban directamente. Se fija la IPv4 local de la subred; la vinculación sigue siendo obligatoria.")
  StringGadget(#ClaveVinculo,12,180,180,30,"") : Interfaz_Registrar(*obj,#ClaveVinculo,0)
  StringGadget(#WifiIP,204,180,180,30,"192.168.73.1") : Interfaz_Registrar(*obj,#WifiIP,0)
  ButtonGadget(#WifiConectar,396,180,164,30,"Conectar / vincular") : Interfaz_Registrar(*obj,#WifiConectar,0)
  ButtonGadget(#BuscarTD,572,180,124,30,"Buscar") : Interfaz_Registrar(*obj,#BuscarTD,0)
  ButtonGadget(#AbrirWifiPC,708,180,80,30,"WiFi…") : Interfaz_Registrar(*obj,#AbrirWifiPC,0)
  CheckBoxGadget(#AutoReconectar,12,220,470,24,"Recuperar automáticamente el control (15 min)") : SetGadgetState(#AutoReconectar,1) : Interfaz_Registrar(*obj,#AutoReconectar,0)
  ButtonGadget(#PermisosWifi,516,218,272,28,"Permiso WiFi / ubicación de Windows") : Interfaz_Registrar(*obj,#PermisosWifi,0)
  CheckBoxGadget(#PreferirAP,12,250,450,24,"Preferir T-Dongle si el SSID es el mismo") : Interfaz_Registrar(*obj,#PreferirAP,0)
  ButtonGadget(#ForzarAP,516,248,272,28,"Conectar al AP del T-Dongle") : Interfaz_Registrar(*obj,#ForzarAP,0)
  GadgetToolTip(#PreferirAP,"Solicita el BSSID exacto a Windows una vez por intento. Puede cortar Internet unos segundos; desmarca para conservar LAN.")
  TextGadget(#DescubrimientoInfo,12,282,484,38,"Conectar usa la IP LAN indicada; Buscar localiza el dispositivo por UDP.") : Interfaz_Registrar(*obj,#DescubrimientoInfo,0)
  Interfaz_Etiqueta(*obj,0,510,285,112,20,"IP local (opcional)")
  StringGadget(#OrigenControl,628,282,160,28,"") : Interfaz_Registrar(*obj,#OrigenControl,0)
  GadgetToolTip(#OrigenControl,"Déjalo vacío para elegir automáticamente la IPv4 WiFi/Ethernet. Si falla con VPN, escribe la IP del adaptador físico del PC (no la del T-Dongle ni la de WireGuard). Desactiva la migración automática AP/LAN mientras esté fijada.")
  CanvasGadget(#Radar,12,324,776,150) : Interfaz_Registrar(*obj,#Radar,0,#Ancla_Alto)
  GadgetToolTip(#Radar,"TX muestra el techo configurado y leído del controlador WiFi; no es la potencia instantánea radiada.")
  CloseGadgetList()

  AddGadgetItem(#Pestanas,-1,"Notas USB",ImageID(2301))
  ScrollAreaGadget(#ScrollTeclado,0,0,800,450,800,450,16,#PB_ScrollArea_Flat)
  ButtonGadget(#DocumentoNuevo,12,12,88,30,"Nuevo") : Interfaz_Registrar(*obj,#DocumentoNuevo,1)
  ButtonGadget(#DocumentoAbrir,110,12,100,30,"Abrir TXT…") : Interfaz_Registrar(*obj,#DocumentoAbrir,1)
  ButtonGadget(#DocumentoGuardar,220,12,100,30,"Guardar…") : Interfaz_Registrar(*obj,#DocumentoGuardar,1)
  ButtonGadget(#DocumentoAdaptar,330,12,230,30,"Adaptar comillas y guiones") : Interfaz_Registrar(*obj,#DocumentoAdaptar,1)
  ComboBoxGadget(#DocumentoRitmo,576,12,212,30) : Interfaz_Registrar(*obj,#DocumentoRitmo,1)
  AddGadgetItem(#DocumentoRitmo,-1,"Rápido · 8 ms/informe") : AddGadgetItem(#DocumentoRitmo,-1,"Normal · 20 ms/informe") : AddGadgetItem(#DocumentoRitmo,-1,"Compatible · 40 ms/informe") : SetGadgetState(#DocumentoRitmo,1)
  TextGadget(#ArchivoNotas,12,54,776,22,"Notas nuevas") : Interfaz_Registrar(*obj,#ArchivoNotas,1)
  EditorGadget(#HidTexto,12,82,776,206) : SetGadgetFont(#HidTexto,FontID(#FuenteEditor)) : Interfaz_Registrar(*obj,#HidTexto,1,#Ancla_Alto)
  SetGadgetColor(#HidTexto,#PB_Gadget_BackColor,RGB(253,253,255))
  GadgetToolTip(#HidTexto,"Texto ES-ES; Intro y Tab son teclas reales. Prepara el documento, cambia al editor de destino y confirma con BOOT.")
  TextGadget(#HidValidacion,12,300,776,46,"") : Interfaz_Registrar(*obj,#HidValidacion,1,#Ancla_Abajo)
  ButtonGadget(#HidEnviar,12,356,420,32,"Preparar documento · confirmar con BOOT") : Interfaz_Registrar(*obj,#HidEnviar,1,#Ancla_Abajo)
  ButtonGadget(#HidCancelar,448,356,200,32,"Cancelar documento") : Interfaz_Registrar(*obj,#HidCancelar,1,#Ancla_Abajo)
  ProgressBarGadget(#DocumentoProgreso,12,400,776,16,0,32768) : Interfaz_Registrar(*obj,#DocumentoProgreso,1,#Ancla_Abajo)
  TextGadget(#HidEstado,12,426,776,22,"Sin documento enviado.") : Interfaz_Registrar(*obj,#HidEstado,1,#Ancla_Abajo)
  CloseGadgetList()

  AddGadgetItem(#Pestanas,-1,"Pantalla",ImageID(2302))
  ScrollAreaGadget(#ScrollPantalla,0,0,800,450,800,514,16,#PB_ScrollArea_Flat)
  ComboBoxGadget(#ContenidoTipo,12,12,180,30) : AddGadgetItem(#ContenidoTipo,-1,"Mensaje") : AddGadgetItem(#ContenidoTipo,-1,"Imagen")
  Protected historia.i
  For historia=0 To #HISTORIAS_TOTAL-1 : AddGadgetItem(#ContenidoTipo,-1,Historia_Nombre(historia)) : Next
  SetGadgetState(#ContenidoTipo,0) : Interfaz_Registrar(*obj,#ContenidoTipo,2)
  ButtonGadget(#ContenidoCargar,204,12,118,30,"Elegir imagen…") : Interfaz_Registrar(*obj,#ContenidoCargar,2)
  Interfaz_Etiqueta(*obj,2,332,17,162,24,"Duración (s)")
  SpinGadget(#ContenidoDuracion,504,12,72,30,1,30,#PB_Spin_Numeric) : SetGadgetState(#ContenidoDuracion,10) : SetGadgetText(#ContenidoDuracion,"10") : Interfaz_Registrar(*obj,#ContenidoDuracion,2)
  ButtonGadget(#GirarPantalla,606,12,182,30,"Girar TFT 180°") : Interfaz_Registrar(*obj,#GirarPantalla,2)
  EditorGadget(#ContenidoTexto,12,54,776,64) : Interfaz_Registrar(*obj,#ContenidoTexto,2)
  Interfaz_Etiqueta(*obj,2,12,132,72,24,"Tamaño")
  SpinGadget(#ContenidoTamano,90,126,72,30,6,30,#PB_Spin_Numeric) : SetGadgetState(#ContenidoTamano,12) : Interfaz_Registrar(*obj,#ContenidoTamano,2)
  Interfaz_Etiqueta(*obj,2,180,132,22,24,"X")
  SpinGadget(#ContenidoX,205,126,72,30,0,159,#PB_Spin_Numeric) : SetGadgetState(#ContenidoX,2) : Interfaz_Registrar(*obj,#ContenidoX,2)
  Interfaz_Etiqueta(*obj,2,296,132,22,24,"Y")
  SpinGadget(#ContenidoY,321,126,72,30,0,59,#PB_Spin_Numeric) : SetGadgetState(#ContenidoY,2) : Interfaz_Registrar(*obj,#ContenidoY,2)
  CheckBoxGadget(#ContenidoPermanente,414,126,374,30,"Salvapantallas hasta BOOT") : Interfaz_Registrar(*obj,#ContenidoPermanente,2)
  TextGadget(#ContenidoDetalle,12,170,776,24,"Escribe hasta 120 caracteres.") : Interfaz_Registrar(*obj,#ContenidoDetalle,2)
  ImageGadget(#ContenidoVista,160,202,480,180,0,#PB_Image_Border) : Interfaz_Registrar(*obj,#ContenidoVista,2)
  ButtonGadget(#PantallaEnviar,12,398,240,32,"Enviar contenido") : Interfaz_Registrar(*obj,#PantallaEnviar,2)
  ProgressBarGadget(#ContenidoProgreso,270,405,518,18,0,#TFT_BYTES) : Interfaz_Registrar(*obj,#ContenidoProgreso,2)
  TextGadget(#PantallaInfo,12,442,776,28,"El repetidor continúa durante el envío.") : Interfaz_Registrar(*obj,#PantallaInfo,2)
  ComboBoxGadget(#WifiPagina,12,482,216,30) : Interfaz_Registrar(*obj,#WifiPagina,2)
  AddGadgetItem(#WifiPagina,-1,"Inicio") : AddGadgetItem(#WifiPagina,-1,"Estado del repetidor") : AddGadgetItem(#WifiPagina,-1,"Energía") : SetGadgetState(#WifiPagina,0)
  ButtonGadget(#WifiAplicarPagina,240,482,204,30,"Mostrar vista técnica") : Interfaz_Registrar(*obj,#WifiAplicarPagina,2)
  TextGadget(#GiroPantallaInfo,464,486,324,24,"Orientación pendiente") : Interfaz_Registrar(*obj,#GiroPantallaInfo,2)
  CloseGadgetList()

  AddGadgetItem(#Pestanas,-1,"WiFi y LED",ImageID(2303))
  ScrollAreaGadget(#ScrollUSB,0,0,800,450,800,440,16,#PB_ScrollArea_Flat)
  Interfaz_Etiqueta(*obj,3,12,10,480,22,"Red de origen · router")
  Interfaz_Etiqueta(*obj,3,512,10,276,22,"Contraseña del router")
  StringGadget(#Entrada,12,36,480,30,"") : Interfaz_Registrar(*obj,#Entrada,3)
  StringGadget(#ClaveEntrada,512,36,276,30,"",#PB_String_Password) : Interfaz_Registrar(*obj,#ClaveEntrada,3)
  Interfaz_Etiqueta(*obj,3,12,78,480,22,"Red emitida por el T-Dongle")
  Interfaz_Etiqueta(*obj,3,512,78,276,22,"Contraseña de salida")
  StringGadget(#Salida,12,104,480,30,"") : Interfaz_Registrar(*obj,#Salida,3)
  StringGadget(#ClaveSalida,512,104,276,30,"",#PB_String_Password) : Interfaz_Registrar(*obj,#ClaveSalida,3)
  ButtonGadget(#LeerPerfil,12,146,150,30,"Leer perfil") : Interfaz_Registrar(*obj,#LeerPerfil,3)
  ButtonGadget(#Configurar,174,146,178,30,"Guardar y probar") : Interfaz_Registrar(*obj,#Configurar,3)
  ButtonGadget(#Clonar,364,146,424,30,"Usar el mismo SSID y contraseña") : Interfaz_Registrar(*obj,#Clonar,3)
  Interfaz_Etiqueta(*obj,3,12,188,776,42,"Salida vacía crea Nombre-TD. Clave vacía conserva la guardada o copia la del router para una red nueva. Cambiar la red puede cortar sus clientes.")
  TextGadget(#PerfilInfo,12,236,776,34,"Perfil pendiente de lectura.") : Interfaz_Registrar(*obj,#PerfilInfo,3)
  Interfaz_Etiqueta(*obj,3,12,280,130,22,"Brillo TFT")
  ComboBoxGadget(#Brillo,144,276,130,30) : Interfaz_Registrar(*obj,#Brillo,3)
  AddGadgetItem(#Brillo,-1,"5 %") : AddGadgetItem(#Brillo,-1,"10 %") : AddGadgetItem(#Brillo,-1,"15 %") : AddGadgetItem(#Brillo,-1,"20 %") : AddGadgetItem(#Brillo,-1,"25 %")
  AddGadgetItem(#Brillo,-1,"40 %") : AddGadgetItem(#Brillo,-1,"60 %") : AddGadgetItem(#Brillo,-1,"80 %") : AddGadgetItem(#Brillo,-1,"100 %") : SetGadgetState(#Brillo,-1)
  ; Datos numericos exactos compartidos con los escalones del menu local.
  SetGadgetItemData(#Brillo,0,13) : SetGadgetItemData(#Brillo,1,26) : SetGadgetItemData(#Brillo,2,38)
  SetGadgetItemData(#Brillo,3,51) : SetGadgetItemData(#Brillo,4,64) : SetGadgetItemData(#Brillo,5,102)
  SetGadgetItemData(#Brillo,6,153) : SetGadgetItemData(#Brillo,7,204) : SetGadgetItemData(#Brillo,8,255)
  GadgetToolTip(#Brillo,"Brillo solicitado. AP, LAN y menú local usan los mismos escalones; el regulador conserva la protección térmica.")
  ButtonGadget(#AplicarBrillo,286,276,110,30,"Aplicar") : Interfaz_Registrar(*obj,#AplicarBrillo,3)
  Interfaz_Etiqueta(*obj,3,420,280,100,22,"Máximo TX")
  ComboBoxGadget(#Potencia,522,276,144,30) : Interfaz_Registrar(*obj,#Potencia,3)
  AddGadgetItem(#Potencia,-1,"7 dBm") : AddGadgetItem(#Potencia,-1,"8,5 dBm") : AddGadgetItem(#Potencia,-1,"11 dBm") : AddGadgetItem(#Potencia,-1,"14 dBm") : AddGadgetItem(#Potencia,-1,"18 dBm") : AddGadgetItem(#Potencia,-1,"20 dBm") : SetGadgetState(#Potencia,-1)
  ButtonGadget(#AplicarPotencia,678,276,110,30,"Aplicar") : Interfaz_Registrar(*obj,#AplicarPotencia,3)
  GadgetToolTip(#Potencia,"Techo de TX automático. Tras un corte largo, reposo a 11 dBm como máximo; BOOT reactiva la búsqueda.")
  Interfaz_Etiqueta(*obj,3,12,322,776,22,"LED trasero · transiciones suaves y límites térmicos")
  ComboBoxGadget(#LuzModo,12,350,144,30) : Interfaz_Registrar(*obj,#LuzModo,3)
  AddGadgetItem(#LuzModo,-1,"Apagado") : AddGadgetItem(#LuzModo,-1,"Discreto") : AddGadgetItem(#LuzModo,-1,"Ambiente") : SetGadgetState(#LuzModo,-1)
  ComboBoxGadget(#LuzNivel,168,350,144,30) : Interfaz_Registrar(*obj,#LuzNivel,3)
  AddGadgetItem(#LuzNivel,-1,"Sin luz") : AddGadgetItem(#LuzNivel,-1,"Muy tenue") : AddGadgetItem(#LuzNivel,-1,"Tenue") : AddGadgetItem(#LuzNivel,-1,"Moderado") : SetGadgetState(#LuzNivel,-1)
  ButtonGadget(#LuzAplicar,324,350,220,30,"Guardar iluminación") : Interfaz_Registrar(*obj,#LuzAplicar,3)
  ButtonGadget(#LuzActualizar,556,350,232,30,"Leer ajuste actual") : Interfaz_Registrar(*obj,#LuzActualizar,3)
  TextGadget(#BrilloEstado,12,390,776,26,"TFT: brillo efectivo pendiente de lectura.") : Interfaz_Registrar(*obj,#BrilloEstado,3)
  TextGadget(#LuzEstado,12,416,776,38,"Iluminación pendiente de lectura.") : Interfaz_Registrar(*obj,#LuzEstado,3)
  CloseGadgetList()

  AddGadgetItem(#Pestanas,-1,"Diagnóstico",ImageID(2304))
  ScrollAreaGadget(#ScrollDiagnostico,0,0,800,450,800,550,16,#PB_ScrollArea_Flat)
  EditorGadget(#Estado,12,12,776,180,#PB_Editor_ReadOnly) : Interfaz_Registrar(*obj,#Estado,4,#Ancla_Alto)
  ButtonGadget(#Guardar,12,204,178,30,"Guardar diagnóstico…") : Interfaz_Registrar(*obj,#Guardar,4,#Ancla_Abajo)
  ButtonGadget(#Probar,202,204,236,30,"Comprobar acceso a Internet") : Interfaz_Registrar(*obj,#Probar,4,#Ancla_Abajo)
  TextGadget(#ResumenRendimiento,12,248,776,60,"Sin datos de radio, memoria o reinicios.") : Interfaz_Registrar(*obj,#ResumenRendimiento,4,#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,12,312,776,22,"Comparativa manual · mide con el mismo servidor y condiciones",#Ancla_Abajo)
  StringGadget(#MedidaDestino,12,342,776,30,"") : GadgetToolTip(#MedidaDestino,"Servidor o nombre del ensayo externo") : Interfaz_Registrar(*obj,#MedidaDestino,4,#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,12,386,144,20,"Bajada Mbps",#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,170,386,144,20,"Subida Mbps",#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,328,386,144,20,"Ping ms",#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,486,386,144,20,"Jitter ms",#Ancla_Abajo)
  Interfaz_Etiqueta(*obj,4,644,386,144,20,"Pérdida %",#Ancla_Abajo)
  StringGadget(#MedidaBajada,12,412,144,30,"") : Interfaz_Registrar(*obj,#MedidaBajada,4,#Ancla_Abajo)
  StringGadget(#MedidaSubida,170,412,144,30,"") : Interfaz_Registrar(*obj,#MedidaSubida,4,#Ancla_Abajo)
  StringGadget(#MedidaLatencia,328,412,144,30,"") : Interfaz_Registrar(*obj,#MedidaLatencia,4,#Ancla_Abajo)
  StringGadget(#MedidaJitter,486,412,144,30,"") : Interfaz_Registrar(*obj,#MedidaJitter,4,#Ancla_Abajo)
  StringGadget(#MedidaPerdida,644,412,144,30,"") : Interfaz_Registrar(*obj,#MedidaPerdida,4,#Ancla_Abajo)
  ButtonGadget(#MedidaRegistrar,12,456,420,30,"Registrar ensayo en el enlace actual") : Interfaz_Registrar(*obj,#MedidaRegistrar,4,#Ancla_Abajo)
  ButtonGadget(#MedidaLimpiar,448,456,180,30,"Borrar muestras") : Interfaz_Registrar(*obj,#MedidaLimpiar,4,#Ancla_Abajo)
  TextGadget(#MedidaInfo,12,500,776,48,"Directa: sin muestra"+#CRLF$+"Repetida: sin muestra") : Interfaz_Registrar(*obj,#MedidaInfo,4,#Ancla_Abajo)
  CloseGadgetList()

  AddGadgetItem(#Pestanas,-1,"Ayuda VPN",ImageID(2305))
  ScrollAreaGadget(#ScrollAyudaVPN,0,0,800,450,800,500,16,#PB_ScrollArea_Flat)
  Interfaz_Etiqueta(*obj,5,12,12,776,24,"Compatibilidad con VPN · acceso local al T-Dongle")
  EditorGadget(#AyudaVPNTexto,12,44,776,340,#PB_Editor_ReadOnly) : Interfaz_Registrar(*obj,#AyudaVPNTexto,5,#Ancla_Alto)
  SetGadgetText(#AyudaVPNTexto,AyudaVPN_Texto())
  Interfaz_Etiqueta(*obj,5,12,394,776,22,"WireGuard IPv4 · sin kill switch: posibles fugas IP y DNS",#Ancla_Abajo)
  StringGadget(#AyudaVPNLinea,12,420,776,28,#VPN_WIREGUARD_IPV4,#PB_String_ReadOnly) : Interfaz_Registrar(*obj,#AyudaVPNLinea,5,#Ancla_Abajo)
  ButtonGadget(#AyudaVPNCopiar,12,460,260,30,"Copiar línea AllowedIPs") : Interfaz_Registrar(*obj,#AyudaVPNCopiar,5,#Ancla_Abajo)
  ButtonGadget(#AyudaVPNVolver,284,460,210,30,"Volver a Conexión") : Interfaz_Registrar(*obj,#AyudaVPNVolver,5,#Ancla_Abajo)
  CloseGadgetList() : CloseGadgetList()

  SetGadgetColor(#RedOrigen,#PB_Gadget_BackColor,RGB(236,245,254))
  SetGadgetColor(#RedEmitida,#PB_Gadget_BackColor,RGB(232,247,241))
  SetGadgetColor(#ArchivoNotas,#PB_Gadget_FrontColor,Estilo_Color(1))
  SetGadgetColor(#LuzEstado,#PB_Gadget_FrontColor,Estilo_Color(3))
  If Not Imagen_Iniciar() : Visualizacion_Avisar(*obj,"No se pudo inicializar la vista previa.") : EndIf
  Enlace_Consultar(@*obj\enlace) : *obj\ultimaConsultaEnlace=ElapsedMilliseconds()
  Interfaz_Redimensionar(*obj) : Interfaz_Pagina(*obj,0) : Visualizacion_ActualizarControles(*obj) : Radar_Dibujar(*obj)
EndProcedure
