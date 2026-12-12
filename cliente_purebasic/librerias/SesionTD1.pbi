; COM-01/02/04: sesiones acotadas; no repetir ordenes tras fallo.
; Libreria de sesion TD1. Sin gadgets, ventanas, ni estado global mutable.
Enumeration
  #Sesion_Nada
  #Sesion_Respuesta
  #Sesion_Enviada
  #Sesion_ErrorEscritura
  #Sesion_Caducada
  #Sesion_Desconectada
  #Sesion_CanalInvalido
EndEnumeration
Structure SesionTD1
  seguro.SeguridadTD
  puerto.CanalTD1
  lector.TD1_Lector
  respuesta.TD1_Respuesta
  abierto.b
  listo.b
  perfilLeido.b
  pendiente.q
  secuencia.q
  instante.q
  siguiente.q
  verboPendiente.s
  verboRecibido.s
  txCantidad.i
  txPosicion.i
  salida.a[#TD_MAX_ORDEN+2]
EndStructure
Procedure Sesion_Cerrar(*obj.SesionTD1)
  Seguro_Cerrar(@*obj\seguro)
  If *obj\abierto : *obj\puerto\cerrar(@*obj\puerto) : EndIf
  *obj\abierto=0 : *obj\listo=0 : *obj\pendiente=0 : *obj\perfilLeido=0
  FillMemory(@*obj\salida[0],#TD_MAX_ORDEN+2,0) : *obj\txCantidad=0 : *obj\txPosicion=0
  TD1_Reiniciar(@*obj\lector)
  FillMemory(@*obj\lector\datos[0],#TD1_MAX_RESPUESTA,0)
  ClearStructure(@*obj\respuesta,TD1_Respuesta)
  *obj\verboPendiente="" : *obj\verboRecibido=""
EndProcedure
Procedure.b Sesion_Abrir(*obj.SesionTD1,nombre.s)
  If *obj\abierto : ProcedureReturn #False : EndIf
  If Not *obj\puerto\abrir(@*obj\puerto,nombre) : ProcedureReturn #False : EndIf
  *obj\abierto=1 : *obj\listo=0 : *obj\perfilLeido=0 : *obj\siguiente=0
  TD1_Reiniciar(@*obj\lector)
  ProcedureReturn #True
EndProcedure
Procedure.i Sesion_Enviar(*obj.SesionTD1,verbo.s,args.s,ahora.q)
  Protected texto.s,n.i,escritos.i
  If Not *obj\abierto Or *obj\pendiente : ProcedureReturn #Sesion_Nada : EndIf
  If verbo<>"HOLA" And verbo<>"VINCULAR" And verbo<>"REANUDAR" And Not *obj\seguro\vinculada : ProcedureReturn #Sesion_Nada : EndIf
  *obj\secuencia+1 : If *obj\secuencia>4294967295 : *obj\secuencia=1 : EndIf
  texto=TD1_Orden(*obj\secuencia,verbo,args)
  If texto="" : ProcedureReturn #Sesion_Nada : EndIf
  If verbo<>"HOLA" And verbo<>"VINCULAR" And verbo<>"REANUDAR"
    texto=Seguro_Envolver(@*obj\seguro,*obj\secuencia,RemoveString(texto,#LF$))
    If texto="" : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_CanalInvalido : EndIf
    texto=TD1_Orden(*obj\secuencia,"CANAL",texto)
    If texto="" : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_CanalInvalido : EndIf
  EndIf
  n=Len(texto)
  PokeS(@*obj\salida[0],texto,-1,#PB_Ascii|#PB_String_NoZero)
  escritos=*obj\puerto\escribir(@*obj\puerto,@*obj\salida[0],n)
  If escritos<0 Or escritos>n : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_ErrorEscritura : EndIf
  *obj\txCantidad=n : *obj\txPosicion=escritos
  If escritos=n : FillMemory(@*obj\salida[0],n,0) : *obj\txCantidad=0 : EndIf
  *obj\pendiente=*obj\secuencia : *obj\verboPendiente=verbo : *obj\instante=ahora
  ProcedureReturn #Sesion_Enviada ; peticion enviada, no confirmada
EndProcedure
Procedure.i Sesion_Atender(*obj.SesionTD1,ahora.q)
  Protected i.i,resultado.i,byte.a,plano.s,interior.TD1_Respuesta
  If Not *obj\abierto : ProcedureReturn #Sesion_Nada : EndIf
  If *obj\pendiente And ahora-*obj\instante>10000 : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_Caducada : EndIf
  If *obj\txCantidad
    resultado=*obj\puerto\escribir(@*obj\puerto,@*obj\salida[*obj\txPosicion],*obj\txCantidad-*obj\txPosicion)
    If resultado<0 Or resultado>*obj\txCantidad-*obj\txPosicion : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_ErrorEscritura : EndIf
    *obj\txPosicion+resultado
    If *obj\txPosicion<*obj\txCantidad : ProcedureReturn #Sesion_Nada : EndIf
    FillMemory(@*obj\salida[0],*obj\txCantidad,0) : *obj\txCantidad=0
  EndIf
  For i=1 To 2048
    If *obj\puerto\disponible(@*obj\puerto)<=0 : Break : EndIf
    If *obj\puerto\leer(@*obj\puerto,@byte,1)<>1 : Break : EndIf
    resultado=TD1_RecibirByte(@*obj\lector,byte)
    If resultado=1
      If TD1_Analizar(*obj\lector\texto,@*obj\respuesta) And *obj\pendiente And *obj\respuesta\identificador=*obj\pendiente
        If *obj\verboPendiente<>"HOLA" And *obj\verboPendiente<>"VINCULAR" And *obj\verboPendiente<>"REANUDAR"
          plano=Seguro_Descifrar(@*obj\seguro,*obj\pendiente,*obj\respuesta\cuerpo)
          If plano="" Or Not TD1_Analizar(plano,@interior) Or interior\identificador<>*obj\pendiente : Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_CanalInvalido : EndIf
          CopyStructure(@interior,@*obj\respuesta,TD1_Respuesta)
        EndIf
        *obj\verboRecibido=*obj\verboPendiente : *obj\pendiente=0 : *obj\siguiente=ahora+2000
        TD1_Reiniciar(@*obj\lector)
        ProcedureReturn #Sesion_Respuesta
      EndIf
      TD1_Reiniciar(@*obj\lector)
    EndIf
  Next
  If *obj\puerto\red And Not *obj\puerto\abierto
    Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_Desconectada
  EndIf
  If *obj\pendiente And ahora-*obj\instante>10000
    Sesion_Cerrar(*obj) : ProcedureReturn #Sesion_Caducada
  EndIf
  ProcedureReturn #Sesion_Nada
EndProcedure
