; RED-05/06: comparacion de ensayos externos introducidos por el usuario.
; Una muestra no equivale a caudal medido por PureBasic ni a ruta verificada.
; Nunca cambia el AP. La recomendacion exige mismo par de BSSID, destino,
; condiciones declaradas y antiguedad menor de 15 minutos.
Structure MedidaEnlace
  valida.b
  cuando.q
  ap.s
  origen.s
  destino.s
  bajada.d
  subida.d
  latencia.d
  jitter.d
  perdida.d
EndStructure
Procedure.b Medida_Numero(texto.s,*valor.Double,maximo.d)
  Protected i.i,c.s,separadores.i,digitos.i
  texto=Trim(texto)
  If Len(texto)<1 Or Len(texto)>14 : ProcedureReturn #False : EndIf
  For i=1 To Len(texto)
    c=Mid(texto,i,1)
    If c="." Or c="," : separadores+1
    ElseIf FindString("0123456789",c) : digitos+1
    Else : ProcedureReturn #False : EndIf
  Next
  If Not digitos Or separadores>1 : ProcedureReturn #False : EndIf
  *valor\d=ValD(ReplaceString(texto,",","."))
  ProcedureReturn Bool(*valor\d>=0 And *valor\d<=maximo)
EndProcedure
Procedure.b Medida_Favorece(*a.MedidaEnlace,*b.MedidaEnlace)
  ; Margen conservador: no degradar caudal >10%, latencia/jitter >5 ms,
  ; perdida >1 punto; exigir al menos una mejora material.
  If *a\bajada<*b\bajada*0.9 Or *a\subida<*b\subida*0.9 Or *a\latencia>*b\latencia+5 Or *a\jitter>*b\jitter+5 Or *a\perdida>*b\perdida+1 : ProcedureReturn #False : EndIf
  ProcedureReturn Bool((*b\bajada>0 And *a\bajada>=*b\bajada*1.15) Or (*b\subida>0 And *a\subida>=*b\subida*1.15) Or *a\latencia+5<=*b\latencia Or *a\jitter+5<=*b\jitter Or *a\perdida+1<=*b\perdida)
EndProcedure
Procedure.i Medida_Comparar(*directa.MedidaEnlace,*repetida.MedidaEnlace,ahora.q)
  If Not *directa\valida Or Not *repetida\valida : ProcedureReturn 0 : EndIf
  If *directa\ap<>*repetida\ap Or *directa\origen<>*repetida\origen Or *directa\destino<>*repetida\destino : ProcedureReturn 0 : EndIf
  If ahora<*directa\cuando Or ahora<*repetida\cuando Or ahora-*directa\cuando>900000 Or ahora-*repetida\cuando>900000 : ProcedureReturn 0 : EndIf
  Protected d.b=Medida_Favorece(*directa,*repetida),r.b=Medida_Favorece(*repetida,*directa)
  If d And Not r : ProcedureReturn 1 : EndIf
  If r And Not d : ProcedureReturn 2 : EndIf
  ProcedureReturn 3 ; empate, compensacion o evidencia insuficiente
EndProcedure
Procedure.s Medida_Texto(*obj.MedidaEnlace)
  If Not *obj\valida : ProcedureReturn "sin muestra" : EndIf
  ProcedureReturn StrD(*obj\bajada,1)+" / "+StrD(*obj\subida,1)+" Mbps; "+StrD(*obj\latencia,1)+" ms; jitter "+StrD(*obj\jitter,1)+"; pérdida "+StrD(*obj\perdida,1)+" %"
EndProcedure
