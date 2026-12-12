; Politica de edicion C4, independiente de la ventana y del transporte.
; Una clave vacia conserva la anterior SOLO si existe perfil y no cambia su SSID.
Procedure.s Configuracion_Error(entrada.s,salida.s,clave1.s,clave2.s,existente.b,entradaGuardada.s,salidaGuardada.s,copiarSalida.b=#False)
  If Not TD1_SsidValido(entrada) : ProcedureReturn "Nombre de la red del router: debe ocupar entre 1 y 32 bytes UTF-8." : EndIf
  If Not TD1_SsidValido(salida) : ProcedureReturn "Nombre de la red repetida: debe ocupar entre 1 y 32 bytes UTF-8." : EndIf
  If CompareMemoryString(@entrada,@salida,#PB_String_CaseSensitive)=#PB_String_Equal And (clave1="" Or clave2="" Or CompareMemoryString(@clave1,@clave2,#PB_String_CaseSensitive)<>#PB_String_Equal) : ProcedureReturn "Para SSID común utiliza el botón Misma red, que copia la clave sin mostrarla." : EndIf
  If TD1_Clave(clave1)="" : ProcedureReturn "Contraseña del router: utiliza 8–63 caracteres ASCII imprimibles." : EndIf
  If Not copiarSalida And TD1_Clave(clave2)="" : ProcedureReturn "Contraseña de la red repetida: utiliza 8–63 caracteres ASCII imprimibles." : EndIf
  If clave1="" And (Not existente Or CompareMemoryString(@entrada,@entradaGuardada,#PB_String_CaseSensitive)<>#PB_String_Equal) : ProcedureReturn "Introduce la contraseña del router: no hay una clave guardada para ese nombre." : EndIf
  If Not copiarSalida And clave2="" And (Not existente Or CompareMemoryString(@salida,@salidaGuardada,#PB_String_CaseSensitive)<>#PB_String_Equal) : ProcedureReturn "Introduce la contraseña de la red repetida: no hay una clave guardada para ese nombre." : EndIf
  ProcedureReturn ""
EndProcedure
; Estados de una edicion: 0 libre, 1 orden en vuelo, 2 prueba, 3 relectura.
Procedure.i Configuracion_Resultado(cuerpo.s)
  If TD1_Campo(cuerpo,"PARADA")="1" : ProcedureReturn -1 : EndIf
  Select TD1_Campo(cuerpo,"RED")
    Case "RESTAURADO" : ProcedureReturn -1
    Case "CONFIRMADO"
      If TD1_Campo(cuerpo,"WIFI")="1" And TD1_Campo(cuerpo,"AP")="1" And TD1_Campo(cuerpo,"AP_ESTADO")="EMITIENDO" : ProcedureReturn 1 : EndIf
  EndSelect
  ProcedureReturn 0
EndProcedure

Procedure.s Configuracion_NombreRepetido(origen.s)
  origen=Trim(origen)
  While StringByteLength(origen,#PB_UTF8)>29 And Len(origen)>0 : origen=Left(origen,Len(origen)-1) : Wend
  If origen="" : ProcedureReturn "T-Dongle-TD" : EndIf
  ProcedureReturn origen+"-TD"
EndProcedure
