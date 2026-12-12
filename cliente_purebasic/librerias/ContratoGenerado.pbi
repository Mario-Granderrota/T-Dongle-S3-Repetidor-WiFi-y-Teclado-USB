; Generado por comun/generar_contrato.py. No editar.
EnableExplicit
#TD_VERSION = "0"
#TD_MAX_ORDEN = 1200
#TD_MAX_RESPUESTA = 3200
#TD_SESION_MS = 180000
#TD_CAMPOS_ESTADO = 71
#TD_PUERTO_MONITOR = 41731
Procedure.b TD_MonitorPermitido(verbo.s)
  ProcedureReturn Bool(verbo="HOLA" Or verbo="VINCULAR" Or verbo="CANAL" Or verbo="REANUDAR")
EndProcedure
Procedure.i TD_Argumentos(verbo.s)
  Select verbo
    Case "HOLA" : ProcedureReturn 0
    Case "ESTADO" : ProcedureReturn 0
    Case "PERFIL" : ProcedureReturn 0
    Case "POTENCIA" : ProcedureReturn 1
    Case "BRILLO" : ProcedureReturn 1
    Case "INTERNET_PROBAR" : ProcedureReturn 0
    Case "CONFIG_EDITAR" : ProcedureReturn 4
    Case "PAGINA" : ProcedureReturn 1
    Case "PANTALLA_INICIO" : ProcedureReturn 4
    Case "PANTALLA_BLOQUE" : ProcedureReturn 3
    Case "PANTALLA_FIN" : ProcedureReturn 1
    Case "VINCULAR" : ProcedureReturn 2
    Case "CANAL" : ProcedureReturn 4
    Case "ESCRIBIR_INICIO" : ProcedureReturn 2
    Case "ESCRIBIR_BLOQUE" : ProcedureReturn 2
    Case "ESCRIBIR_LISTO" : ProcedureReturn 0
    Case "ESCRIBIR_CANCELAR" : ProcedureReturn 0
    Case "LUZ" : ProcedureReturn 2
    Case "ORIENTACION" : ProcedureReturn 1
    Case "REANUDAR" : ProcedureReturn 2
  EndSelect
  ProcedureReturn -1
EndProcedure
Procedure.b TD_PotenciaValida(valor.q)
  ProcedureReturn Bool(valor=28 Or valor=34 Or valor=44 Or valor=56 Or valor=72 Or valor=80)
EndProcedure
Procedure.i TD_Potencia4(indice.i)
  Select indice
    Case 0 : ProcedureReturn 28
    Case 1 : ProcedureReturn 34
    Case 2 : ProcedureReturn 44
    Case 3 : ProcedureReturn 56
    Case 4 : ProcedureReturn 72
    Case 5 : ProcedureReturn 80
  EndSelect
  ProcedureReturn -1
EndProcedure
Procedure.s TD_CampoEstado(indice.i)
  Select indice
    Case 1 : ProcedureReturn "MS"
    Case 2 : ProcedureReturn "CPU"
    Case 3 : ProcedureReturn "CPU_OBJ"
    Case 4 : ProcedureReturn "CPU_OK"
    Case 5 : ProcedureReturn "CPU_CAMBIOS"
    Case 6 : ProcedureReturn "TEMP10"
    Case 7 : ProcedureReturn "TEMP_OK"
    Case 8 : ProcedureReturn "ETAPA"
    Case 9 : ProcedureReturn "PARADA"
    Case 10 : ProcedureReturn "RADIO_OFF"
    Case 11 : ProcedureReturn "WIFI"
    Case 12 : ProcedureReturn "AP"
    Case 13 : ProcedureReturn "NAT"
    Case 14 : ProcedureReturn "CLIENTE"
    Case 15 : ProcedureReturn "CLIENTE_OK"
    Case 16 : ProcedureReturn "RSSI_ORIGEN"
    Case 17 : ProcedureReturn "RSSI_CLIENTE"
    Case 18 : ProcedureReturn "TX4"
    Case 19 : ProcedureReturn "TX4_OBJ"
    Case 20 : ProcedureReturn "TX4_USUARIO"
    Case 21 : ProcedureReturn "TX_OK"
    Case 22 : ProcedureReturn "TX_ERR"
    Case 23 : ProcedureReturn "LIMITE_ENLACE"
    Case 24 : ProcedureReturn "BRILLO"
    Case 25 : ProcedureReturn "BRILLO_MAX"
    Case 26 : ProcedureReturn "PWM_OK"
    Case 27 : ProcedureReturn "IP"
    Case 28 : ProcedureReturn "AP_IP"
    Case 29 : ProcedureReturn "RED"
    Case 30 : ProcedureReturn "AP_ESTADO"
    Case 31 : ProcedureReturn "INTERNET"
    Case 32 : ProcedureReturn "USB_PERFIL"
    Case 33 : ProcedureReturn "USB_OK"
    Case 34 : ProcedureReturn "HID_ESTADO"
    Case 35 : ProcedureReturn "HID_PULSOS"
    Case 36 : ProcedureReturn "BSSID_AP"
    Case 37 : ProcedureReturn "BSSID_ORIGEN"
    Case 38 : ProcedureReturn "HID_REMOTO"
    Case 39 : ProcedureReturn "IE_OK"
    Case 40 : ProcedureReturn "PAGINA"
    Case 41 : ProcedureReturn "HID_PULSOS_REMOTOS"
    Case 42 : ProcedureReturn "TFT_REMOTA"
    Case 43 : ProcedureReturn "TFT_BYTES"
    Case 44 : ProcedureReturn "MENU"
    Case 45 : ProcedureReturn "VINCULO"
    Case 46 : ProcedureReturn "HID_PERMITIDO"
    Case 47 : ProcedureReturn "TFT_PERMITIDA"
    Case 48 : ProcedureReturn "CONFIG_AP"
    Case 49 : ProcedureReturn "HID_CARACTERES"
    Case 50 : ProcedureReturn "CAMBIO_MS"
    Case 51 : ProcedureReturn "AP_SSID"
    Case 52 : ProcedureReturn "ORIGEN_SSID"
    Case 53 : ProcedureReturn "LED_MODO"
    Case 54 : ProcedureReturn "LED_NIVEL"
    Case 55 : ProcedureReturn "LED_RGB"
    Case 56 : ProcedureReturn "LED_ESTADO"
    Case 57 : ProcedureReturn "HID_EMITIDOS"
    Case 58 : ProcedureReturn "HID_RITMO"
    Case 59 : ProcedureReturn "RADIO_CANAL"
    Case 60 : ProcedureReturn "TFT_GIRO"
    Case 61 : ProcedureReturn "NAT_CAMBIOS"
    Case 62 : ProcedureReturn "WIFI_CORTES"
    Case 63 : ProcedureReturn "WIFI_MOTIVO"
    Case 64 : ProcedureReturn "MEM_LIBRE"
    Case 65 : ProcedureReturn "MEM_MIN"
    Case 66 : ProcedureReturn "REINICIO"
    Case 67 : ProcedureReturn "BUFFERS"
    Case 68 : ProcedureReturn "CONTROL_AP"
    Case 69 : ProcedureReturn "MEM_BLOQUE"
    Case 70 : ProcedureReturn "TCP_AP"
    Case 71 : ProcedureReturn "TCP_LAN"
  EndSelect
  ProcedureReturn ""
EndProcedure
#TD_IE_LONGITUD = 18
Procedure.b TD_IE_Prefijo(*datos, longitud.i)
  If Not *datos Or longitud<#TD_IE_LONGITUD : ProcedureReturn #False : EndIf
  ProcedureReturn Bool(PeekA(*datos+0)=221 And PeekA(*datos+1)=16 And PeekA(*datos+2)=2 And PeekA(*datos+3)=84 And PeekA(*datos+4)=68 And PeekA(*datos+5)=1 And PeekA(*datos+6)=84 And PeekA(*datos+7)=68 And PeekA(*datos+8)=8)
EndProcedure
#TFT_ANCHO = 160
#TFT_ALTO = 60
#TFT_BLOQUE = 192
#TFT_DURACION_MIN_MS = 1000
#TFT_DURACION_MAX_MS = 30000
#SEG_ITERACIONES = 100000
#SEG_PIN_CARACTERES = 10
#SEG_VENTANA_MS = 180000
#SEG_SESION_MS = 28800000
