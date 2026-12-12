EnableExplicit
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/ProtocoloTD1.pbi"
XIncludeFile "librerias/SeguridadCanal.pbi"
Procedure Verificar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
EndProcedure
Procedure VerificarLimpieza(*obj.SeguridadTD)
  Protected i.i
  For i=0 To 1311 : Verificar(Bool(*obj\datos[i]=0 And *obj\salida[i]=0),"limpieza trabajo") : Next
  For i=0 To 15 : Verificar(Bool(*obj\iv[i]=0),"limpieza IV") : Next
EndProcedure
OpenConsole()
Define obj.SeguridadTD,reserva.SeguridadTD,recuperada.SeguridadTD,contexto.s,maestra.s,prueba.s,envuelta.s,plano.s,iv.s,cifrado.s,firma.s,cuerpo.s,n.i,p.i,i.i,macAnterior.s,claveRecuperacion.s,macRecuperado.s
Dim entrada.a(1295) : Dim salida.a(1295) : Dim vector.a(15)
Verificar(Seguro_Preparar(@obj,"ABCDEFGHJK","0123456789ABCDEF0123456789ABCDEF"),"preparacion real")
contexto=obj\nonce+":"+obj\cliente : maestra=obj\maestra
Verificar(Bool(Not Seguro_MacIgual("","") And Not Seguro_MacIgual("A","A")),"etiqueta vacia o truncada")
Verificar(Seguro_Aceptar(@obj,Seguro_Hmac(maestra,"TD8-OK:"+contexto)),"aceptacion")
Verificar(Bool(obj\vinculada And Not obj\preparada And obj\maestra=""),"estado final")
; Reserva exclusivamente secreto de recuperacion, como en Transporte_ConservarClave.
reserva\mac=obj\recuperacion : reserva\vinculada=1 : macAnterior=reserva\mac
Verificar(Seguro_PrepararReanudacion(@recuperada,@reserva,"AABBCCDDEEFF00112233445566778899"),"preparar reanudacion")
Verificar(Seguro_AceptarReanudacion(@recuperada,Seguro_Hmac(macAnterior,"TD13-R-OK:"+recuperada\nonce+":"+recuperada\cliente)),"reanudar")
Verificar(Bool(recuperada\mac<>macAnterior And recuperada\contador=0 And recuperada\recuperacion=macAnterior),"renovacion MAC y clave de recuperacion estable")
Verificar(Bool(obj\recuperacion=Seguro_Hmac(maestra,"TD14-RES:"+contexto) And obj\recuperacion<>obj\mac),"separacion de secretos")
macRecuperado=recuperada\mac
; Simular perdida de acuse: conservar raiz original y usar nonce nuevo.
Verificar(Seguro_PrepararReanudacion(@recuperada,@reserva,"FFFFFFFFEEEEEEEEDDDDDDDDCCCCCCCC"),"segundo intento")
Verificar(Seguro_AceptarReanudacion(@recuperada,Seguro_Hmac(macAnterior,"TD13-R-OK:"+recuperada\nonce+":"+recuperada\cliente)),"segundo acuse")
Verificar(Bool(recuperada\mac<>macRecuperado And recuperada\recuperacion=macAnterior),"rekey tras perdida de acuse")
envuelta=Seguro_Envolver(@obj,1,"TD1 1 ESTADO")
Verificar(Bool(envuelta<>"" And obj\contador=1),"envolver") : VerificarLimpieza(@obj)
; Respuesta de servidor sintetica, AES/HMAC reales, sin hardware.
plano="TD1 1 OK PRUEBA" : n=Len(plano) : p=16-n%16
PokeS(@entrada(0),plano,-1,#PB_Ascii|#PB_String_NoZero) : FillMemory(@entrada(n),p,p)
For i=0 To 15 : vector(i)=i : Next
Verificar(AESEncoder(@entrada(0),@salida(0),n+p,@obj\aes[0],256,@vector(0),#PB_Cipher_CBC),"AES respuesta")
iv=Seguro_Hex(@vector(0),16) : cifrado=Seguro_Hex(@salida(0),n+p)
firma=Seguro_Hmac(obj\mac,"TD8:S:"+contexto+":1:1:"+iv+":"+cifrado)
cuerpo="CIFRADO 1 "+iv+" "+cifrado+" "+firma
Verificar(Bool(Seguro_Descifrar(@obj,1,cuerpo)=plano),"respuesta autenticada") : VerificarLimpieza(@obj)
; Una alteracion de etiqueta no devuelve datos y limpia incluso restos previos.
FillMemory(@obj\datos[0],1312,123) : FillMemory(@obj\salida[0],1312,123)
Verificar(Bool(Seguro_Descifrar(@obj,1,Left(cuerpo,Len(cuerpo)-1))=""),"etiqueta truncada") : VerificarLimpieza(@obj)
Verificar(Bool(Seguro_Descifrar(@obj,2,cuerpo)=""),"id distinto") : VerificarLimpieza(@obj)
; Agotar contador debe rechazar, no reutilizar secuencia.
obj\contador=4294967295
Verificar(Bool(Seguro_Envolver(@obj,2,"TD1 2 ESTADO")=""),"contador agotado") : VerificarLimpieza(@obj)
Seguro_Cerrar(@obj) : Seguro_Cerrar(@reserva) : Seguro_Cerrar(@recuperada)
Verificar(Bool(obj\mac="" And obj\contador=0 And Not obj\vinculada),"cierre")
PrintN("OK: PBKDF2, HMAC, AES PureBasic reales; vinculacion, reanudacion, etiquetas truncadas, ID, contador y borrado de buffers.")
End 0
