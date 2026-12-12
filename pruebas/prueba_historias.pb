EnableExplicit
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/ProtocoloTD1.pbi"
XIncludeFile "librerias/SeguridadCanal.pbi"
XIncludeFile "librerias/ContenidoPantalla.pbi"
XIncludeFile "hardware/ImagenPantalla.pbi"
XIncludeFile "hardware/salvapantallas/ArbolNavidad.pbi"
XIncludeFile "hardware/salvapantallas/BelenNavidad.pbi"
XIncludeFile "hardware/salvapantallas/Chimenea.pbi"
XIncludeFile "hardware/salvapantallas/Cafetera.pbi"
XIncludeFile "hardware/salvapantallas/Playa.pbi"
XIncludeFile "hardware/salvapantallas/Familia.pbi"
XIncludeFile "hardware/salvapantallas/Jardin.pbi"
XIncludeFile "hardware/salvapantallas/CafeteraItaliana.pbi"
XIncludeFile "hardware/salvapantallas/OjoSauron.pbi"
XIncludeFile "hardware/salvapantallas/CatalogoHistorias.pbi"
Procedure Verificar(condicion.i,mensaje.s)
  If Not condicion : PrintN("FALLO: "+mensaje) : End 1 : EndIf
EndProcedure
OpenConsole()
Define obj.ContenidoPantalla,orden.OrdenPantalla,seguro.SeguridadTD
Define i.i,n.i,f.i,tipo.s,plano.s,resultado.s,clave.s="0123456789ABCDEF0123456789ABCDEF",destino.s=ProgramParameter(0)
Verificar(Imagen_Iniciar(),"inicio imagen")
Verificar(Bool(Imagen_Mensaje(@obj,"Hola",12,20,10)="" And obj\preparado And obj\tipo="T"),"mensaje")
Verificar(Bool(Imagen_Mensaje(@obj,"Hola",30,159,59)<>"" And Not obj\preparado),"desbordamiento")
seguro\vinculada=1 : seguro\mac=RSet("A",64,"A") : seguro\nonce=Left(seguro\mac,32) : seguro\cliente=seguro\nonce
For i=0 To #HISTORIAS_TOTAL-1
  Verificar(Bool(Historia_Nombre(i)<>"" And Historia_Detalle(i)<>""),"catalogo")
  tipo=Mid("AB"+#TFT_TIPOS_HISTORIA,i+1,1)
  Verificar(Bool(Historia_Preparar(@obj,i)="" And obj\preparado And obj\tipo=tipo),"preparar "+tipo)
  Verificar(Bool(ImageWidth(#ImagenAmpliada)=480 And ImageHeight(#ImagenAmpliada)=180),"vista previa")
  If tipo="F" Or tipo="O" : Verificar(SaveImage(#ImagenAmpliada,destino+"/"+tipo+"_vista.bmp"),"guardar vista") : EndIf
  f=CreateFile(#PB_Any,destino+"/"+tipo+".rgb565") : Verificar(Bool(f<>0),"crear fondo")
  Verificar(Bool(WriteData(f,@obj\datos[0],#TFT_BYTES)=#TFT_BYTES),"guardar fondo") : CloseFile(f)
  Verificar(Contenido_Iniciar(@obj,clave,0),"permanencia")
  Verificar(Contenido_Siguiente(@obj,@orden),"inicio firmado")
  Verificar(Bool(Left(orden\argumentos,10)=tipo+" 0 19200 "),"tipo firmado")
  Verificar(Contenido_Aceptar(@obj,orden\verbo,"RECIBIDOS=0"),"acuse inicio")
  n=0
  While obj\fase=2
    Verificar(Contenido_Siguiente(@obj,@orden),"bloque firmado")
    plano="TD1 4294967295 "+orden\verbo+" "+orden\argumentos
    seguro\contador=4294967294
    resultado=Seguro_Envolver(@seguro,4294967295,plano)
    Verificar(Bool(Len(plano)<=512 And resultado<>"" And Len("TD1 4294967295 CANAL "+resultado)<=#TD_MAX_ORDEN),"limites cifrados")
    Verificar(Contenido_Aceptar(@obj,orden\verbo,"RECIBIDOS="+Str(obj\posicion+obj\ultimoBloque)),"acuse bloque")
    n+1
  Wend
  Verificar(Bool(n=100 And obj\posicion=19200),"100 bloques")
  Verificar(Contenido_Siguiente(@obj,@orden),"fin firmado")
  Verificar(Contenido_Aceptar(@obj,orden\verbo,"TFT_VISIBLE"),"acuse fin")
  PrintN("OK: "+tipo+" "+Historia_Nombre(i)+"; 19200 bytes, vista previa 480x180, 100 bloques cifrados.")
Next
Verificar(Bool(Historia_Preparar(@obj,#HISTORIAS_TOTAL)<>"" And Not obj\preparado),"indice invalido")
For i=0 To 3
  Select i
    Case 0 : obj\tipo=""
    Case 1 : obj\tipo="CK"
    Case 2 : obj\tipo="c"
    Case 3 : obj\tipo="X"
  EndSelect
  obj\preparado=1 : Verificar(Bool(Not Contenido_Iniciar(@obj,clave,0)),"tipo invalido")
Next
PrintN("OK: catalogo, tipos invalidos y texto.")
End 0
