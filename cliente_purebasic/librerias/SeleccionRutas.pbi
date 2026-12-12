; Plan acotado: una direccion por intento, sin repetir. UDP no autentica.
Structure PlanRutas
  cantidad.i
  siguiente.i
  direcciones.s[4]
EndStructure
Procedure Ruta_Agregar(*obj.PlanRutas,ip.s)
  Protected i.i
  If Not Puerto_DireccionValida(ip) Or *obj\cantidad>=4 : ProcedureReturn : EndIf
  For i=0 To *obj\cantidad-1
    If *obj\direcciones[i]=ip : ProcedureReturn : EndIf
  Next
  *obj\direcciones[*obj\cantidad]=ip : *obj\cantidad+1
EndProcedure
Procedure Ruta_Preparar(*obj.PlanRutas,directa.b,ap.s,lan.s,manual.s,ambigua.b=#False)
  ClearStructure(*obj,PlanRutas)
  If directa : Ruta_Agregar(*obj,ap) : EndIf
  If Not ambigua : Ruta_Agregar(*obj,lan) : EndIf
  ; Una direccion introducida por el usuario se conserva como alternativa.
  Ruta_Agregar(*obj,manual)
  If Not directa : Ruta_Agregar(*obj,ap) : EndIf
EndProcedure
Procedure.s Ruta_Siguiente(*obj.PlanRutas)
  If *obj\siguiente>=*obj\cantidad : ProcedureReturn "" : EndIf
  Protected ip.s=*obj\direcciones[*obj\siguiente]
  *obj\siguiente+1 : ProcedureReturn ip
EndProcedure
Procedure.s Ruta_Descripcion(controlAP.b,ipLocal.s,cliente.b)
  If controlAP
    If Puerto_SubredAP(ipLocal) And cliente : ProcedureReturn "AP: control confirmado · una estación asociada" : EndIf
    ProcedureReturn "AP: control autenticado · asociación física sin verificar"
  EndIf
  If Puerto_SubredAP(ipLocal) : ProcedureReturn "LAN: control confirmado · IP local de subred AP" : EndIf
  ProcedureReturn "LAN: control confirmado · RSSI del PC no medible por dongle"
EndProcedure

; El cambio voluntario de ruta nunca cancela un trabajo en curso.
Procedure.b Ruta_MigracionSegura(desde.q,ahora.q,intentada.b,reserva.b,libre.b,hid.s,tft.s)
  If Not desde Or ahora-desde<10000 Or intentada Or Not reserva Or Not libre : ProcedureReturn #False : EndIf
  If Not FindString("|LISTO|FIN_INFORMES|CANCELADO|CADUCADO|ERROR|ERROR_USB|ESPERA_USB|","|"+hid+"|") Or hid="" : ProcedureReturn #False : EndIf
  ProcedureReturn Bool(tft="REPOSO")
EndProcedure
