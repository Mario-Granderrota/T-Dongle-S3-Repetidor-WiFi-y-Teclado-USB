; Asociacion WiFi observada por Native WLAN. No inferirla de IP, SSID ni RSSI.
Enumeration
  #Enlace_Desconocido
  #Enlace_Original
  #Enlace_Repetida
  #Enlace_OtroMismoSSID
  #Enlace_Otro
  #Enlace_SinWifi
  #Enlace_Permiso
  #Enlace_Varias
EndEnumeration
Structure EnlacePC
  ssid.s
  ssidHex.s
  bssid.s
  adaptador.s
  perfil.s
  guid.a[16]
  calidad.i
  rx.i
  tx.i
  numero.i
  error.l
EndStructure
Procedure.b Enlace_MacValida(mac.s)
  Protected i.i
  mac=UCase(mac)
  If Len(mac)<>12 Or mac="000000000000" Or mac="FFFFFFFFFFFF" : ProcedureReturn #False : EndIf
  For i=1 To 12 : If Not FindString("0123456789ABCDEF",Mid(mac,i,1)) : ProcedureReturn #False : EndIf : Next
  ProcedureReturn Bool((Val("$"+Left(mac,2))&1)=0)
EndProcedure
Procedure.s Enlace_MacTexto(mac.s)
  Protected i.i,texto.s
  If Not Enlace_MacValida(mac) : ProcedureReturn "No disponible" : EndIf
  For i=1 To 12 Step 2
    If i>1 : texto+":" : EndIf
    texto+Mid(UCase(mac),i,2)
  Next
  ProcedureReturn texto
EndProcedure
Procedure.b Enlace_LeerAtributos(*obj.EnlacePC,*datos,tamano.i)
  Protected i.i,n.i,c.i,textual.b=#True
  Dim bytesSSID.a(32)
  ClearStructure(*obj,EnlacePC)
  If Not *datos Or tamano<588 Or PeekL(*datos)<>1 : ProcedureReturn #False : EndIf
  n=PeekL(*datos+520)
  If n<1 Or n>32 : ProcedureReturn #False : EndIf
  For i=0 To n-1
    c=PeekA(*datos+524+i) : bytesSSID(i)=c
    *obj\ssidHex+RSet(Hex(c),2,"0")
    If c<32 Or c=127 : textual=#False : EndIf
  Next
  If textual : *obj\ssid=PeekS(@bytesSSID(0),-1,#PB_UTF8) : Else : *obj\ssid="SSID binario ["+*obj\ssidHex+"]" : EndIf
  For i=0 To 5 : *obj\bssid+RSet(Hex(PeekA(*datos+560+i)),2,"0") : Next
  If Not Enlace_MacValida(*obj\bssid) : ProcedureReturn #False : EndIf
  *obj\calidad=PeekL(*datos+576) : *obj\rx=PeekL(*datos+580) : *obj\tx=PeekL(*datos+584)
  If *obj\calidad<0 Or *obj\calidad>100 Or *obj\rx<0 Or *obj\tx<0 : ProcedureReturn #False : EndIf
  *obj\perfil=PeekS(*datos+8,-1,#PB_Unicode)
  *obj\numero=1 : ProcedureReturn #True
EndProcedure
Procedure Enlace_Consultar(*obj.EnlacePC)
  ClearStructure(*obj,EnlacePC)
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_WLAN,#PB_Constant)
    Protected lib.i,version.l,handle.i,*lista,i.i,*entrada,*datos,tam.l,ret.l,tipo.l,n.i,leido.EnlacePC
    CompilerIf Defined(TD_PRUEBA_WLAN,#PB_Constant)
      lib=OpenLibrary(#PB_Any,GetEnvironmentVariable("TD_WLAN_DOBLE"))
    CompilerElse
      lib=OpenLibrary(#PB_Any,"wlanapi.dll")
    CompilerEndIf
    If Not lib : *obj\error=-1 : ProcedureReturn : EndIf
    ret=CallFunction(lib,"WlanOpenHandle",2,0,@version,@handle)
    If ret<>0 : *obj\error=ret : CloseLibrary(lib) : ProcedureReturn : EndIf
    ret=CallFunction(lib,"WlanEnumInterfaces",handle,0,@*lista)
    If ret=0 And *lista
      n=PeekL(*lista)
      ; WLAN_INTERFACE_INFO: GUID 16 + WCHAR[256] 512 + estado DWORD 4.
      If n>=0 And n<=64
        For i=0 To n-1
          *entrada=*lista+8+532*i
          If PeekL(*entrada+528)=1
            *datos=0 : tam=0 : tipo=0
            ret=CallFunction(lib,"WlanQueryInterface",handle,*entrada,7,0,@tam,@*datos,@tipo)
            If ret=0 And Enlace_LeerAtributos(@leido,*datos,tam)
              *obj\numero+1
              If *obj\numero=1
                leido\adaptador=PeekS(*entrada+16,-1,#PB_Unicode)
                CopyMemory(*entrada,@leido\guid[0],16)
                CopyStructure(@leido,*obj,EnlacePC)
              EndIf
            Else
              *obj\error=ret : If ret=0 : *obj\error=-2 : EndIf
            EndIf
            If *datos : CallFunction(lib,"WlanFreeMemory",*datos) : EndIf
          EndIf
        Next
      Else : *obj\error=-2 : EndIf
    Else
      *obj\error=ret : If ret=0 : *obj\error=-2 : EndIf
    EndIf
    If *lista : CallFunction(lib,"WlanFreeMemory",*lista) : EndIf
    CallFunction(lib,"WlanCloseHandle",handle,0) : CloseLibrary(lib)
  CompilerElse
    *obj\error=-3
  CompilerEndIf
EndProcedure
Procedure.i Enlace_Clasificar(*obj.EnlacePC,ap.s,origen.s,vigente.b,ssidOrigenHex.s="")
  If *obj\error=5 : ProcedureReturn #Enlace_Permiso : EndIf
  If *obj\error : ProcedureReturn #Enlace_Desconocido : EndIf
  If *obj\numero=0 : ProcedureReturn #Enlace_SinWifi : EndIf
  If *obj\numero<>1 : ProcedureReturn #Enlace_Varias : EndIf
  If Not vigente Or Not Enlace_MacValida(*obj\bssid) : ProcedureReturn #Enlace_Desconocido : EndIf
  ap=UCase(ap) : origen=UCase(origen)
  If Enlace_MacValida(ap) And Enlace_MacValida(origen) And ap=origen : ProcedureReturn #Enlace_Desconocido : EndIf
  If Enlace_MacValida(ap) And UCase(*obj\bssid)=ap : ProcedureReturn #Enlace_Repetida : EndIf
  If Enlace_MacValida(origen) And UCase(*obj\bssid)=origen : ProcedureReturn #Enlace_Original : EndIf
  If *obj\ssidHex<>"" And UCase(*obj\ssidHex)=UCase(ssidOrigenHex) : ProcedureReturn #Enlace_OtroMismoSSID : EndIf
  ProcedureReturn #Enlace_Otro
EndProcedure
Procedure.s Enlace_Titulo(tipo.i)
  Select tipo
    Case #Enlace_Repetida : ProcedureReturn "RED REPETIDA · PC asociado al T-Dongle"
    Case #Enlace_Original : ProcedureReturn "RED ORIGINAL · PC asociado al router de origen"
    Case #Enlace_OtroMismoSSID : ProcedureReturn "OTRO AP DEL MISMO SSID · BSSID distinto de los dos conocidos"
    Case #Enlace_Otro : ProcedureReturn "OTRA RED · PC asociado a otro punto de acceso"
    Case #Enlace_SinWifi : ProcedureReturn "SIN ASOCIACIÓN WiFi · puede haber otra conexión de red"
    Case #Enlace_Permiso : ProcedureReturn "WiFi SIN VERIFICAR · Windows ha denegado la consulta"
    Case #Enlace_Varias : ProcedureReturn "VARIAS INTERFACES WiFi · asociación de control sin determinar"
    Default : ProcedureReturn "WiFi SIN VERIFICAR · falta un estado actual del T-Dongle o del PC"
  EndSelect
EndProcedure
Procedure.s Enlace_Descripcion(*obj.EnlacePC,ap.s,origen.s,vigente.b=#True,ssidOrigenHex.s="")
  Protected tipo=Enlace_Clasificar(*obj,ap,origen,vigente,ssidOrigenHex)
  If *obj\error=5 : ProcedureReturn "Windows deniega leer SSID/BSSID (error 5). Revisa Privacidad > Ubicación y el acceso de aplicaciones de escritorio. El control por WiFi puede seguir funcionando." : EndIf
  If *obj\error=-3 : ProcedureReturn "La asociación del PC se consulta con Native WLAN en Windows. En este sistema no se atribuye una red sin comprobarla." : EndIf
  If *obj\error : ProcedureReturn "No se puede consultar el WiFi del PC (error "+Str(*obj\error)+")." : EndIf
  If *obj\numero<>1 : ProcedureReturn Enlace_Titulo(tipo) : EndIf
  ProcedureReturn Enlace_Titulo(tipo)+#CRLF$+"SSID del PC: "+*obj\ssid+" · BSSID: "+Enlace_MacTexto(*obj\bssid)+#CRLF$+"Calidad "+Str(*obj\calidad)+" % · RX/TX negociadas "+StrD(*obj\rx/1000.0,1)+"/"+StrD(*obj\tx/1000.0,1)+" Mbps. Asociación observada; la ruta de Internet no se mide aquí."
EndProcedure

; Solo se solicita un BSSID de la misma red usando el perfil existente.
; Devuelve 0 si Windows acepta iniciar la solicitud asincrona, NO si ya se asocio.
; Negativos: datos no verificados (-10), plataforma no compatible (-3), DLL (-1).
Procedure.i Enlace_SolicitarAP(*obj.EnlacePC,objetivo.s,ssidHex.s)
  CompilerIf #PB_Compiler_OS=#PB_OS_Windows Or Defined(TD_PRUEBA_WLAN,#PB_Constant)
    Protected lib.i,version.l,handle.i,ret.l,i.i,perfil.s
    Dim lista.a(19) : Dim parametros.a(39)
    If *obj\error : ProcedureReturn *obj\error : EndIf
    If *obj\numero<>1 Or *obj\perfil="" Or *obj\ssidHex="" Or UCase(*obj\ssidHex)<>UCase(ssidHex) Or Not Enlace_MacValida(objetivo) : ProcedureReturn -10 : EndIf
    If UCase(*obj\bssid)=UCase(objetivo) : ProcedureReturn -11 : EndIf
    ; DOT11_BSSID_LIST: NDIS_OBJECT_HEADER (4), dos ULONG, MAC[6], padding (2).
    PokeA(@lista(0),$80) : PokeA(@lista(1),1) : PokeW(@lista(2),20)
    PokeL(@lista(4),1) : PokeL(@lista(8),1)
    For i=0 To 5 : PokeA(@lista(12+i),Val("$"+Mid(objetivo,i*2+1,2))) : Next
    ; WLAN_CONNECTION_PARAMETERS: modo perfil=0; punteros nativos alineados.
    perfil=*obj\perfil
    CompilerIf #PB_Compiler_Processor=#PB_Processor_x64 Or #PB_Compiler_Processor=#PB_Processor_arm64
      PokeI(@parametros(8),@perfil) : PokeI(@parametros(24),@lista(0)) : PokeL(@parametros(32),1)
    CompilerElse
      PokeI(@parametros(4),@perfil) : PokeI(@parametros(12),@lista(0)) : PokeL(@parametros(16),1)
    CompilerEndIf
    CompilerIf Defined(TD_PRUEBA_WLAN,#PB_Constant)
      lib=OpenLibrary(#PB_Any,GetEnvironmentVariable("TD_WLAN_DOBLE"))
    CompilerElse
      lib=OpenLibrary(#PB_Any,"wlanapi.dll")
    CompilerEndIf
    If Not lib : ProcedureReturn -1 : EndIf
    ret=CallFunction(lib,"WlanOpenHandle",2,0,@version,@handle)
    If ret=0
      ret=CallFunction(lib,"WlanConnect",handle,@*obj\guid[0],@parametros(0),0)
      CallFunction(lib,"WlanCloseHandle",handle,0)
    EndIf
    CloseLibrary(lib) : ProcedureReturn ret
  CompilerElse
    ProcedureReturn -3
  CompilerEndIf
EndProcedure
