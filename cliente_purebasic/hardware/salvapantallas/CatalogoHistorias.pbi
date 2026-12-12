XIncludeFile "VistasProcedimentales.pbi"
; Catalogo de escenas y preparacion del fondo en el PC.
Procedure.s Imagen_Historia(*obj.ContenidoPantalla,tipo.s)
  *obj\preparado=0
  If Len(tipo)<>1 Or Not FindString(#TFT_TIPOS_HISTORIA,tipo) : ProcedureReturn "Historia desconocida." : EndIf
  If Not StartDrawing(ImageOutput(#ImagenContenido)) : ProcedureReturn "No se pudo dibujar la historia." : EndIf
  Select tipo
    Case "C" : Historia_Casa()
    Case "K" : Historia_Cafeteria()
    Case "P" : Historia_Costa()
    Case "F" : Historia_Hogar()
    Case "J" : Historia_Flores()
    Case "M" : Historia_Moka()
    Case "O" : Historia_Ojo()
  EndSelect
  StopDrawing()
  *obj\tipo=tipo
  If Not Imagen_Convertir(*obj) : ProcedureReturn "No se pudo convertir el fondo de la historia." : EndIf
  Select tipo
    Case "M" : Historia_MokaVista()
    Case "F" : Historia_VistaFamilia(?VistaFamilia,?VistaFamiliaFin)
    Case "O" : Historia_VistaOjo(?VistaOjo,?VistaOjoFin)
  EndSelect
  ProcedureReturn ""
EndProcedure

; Catalogo unico para el selector, la preparacion y el texto de ayuda.
#HISTORIAS_TOTAL = 9
Procedure.s Historia_Nombre(indice.i)
  Select indice
    Case 0 : ProcedureReturn "Árbol animado"
    Case 1 : ProcedureReturn "Belén animado"
    Case 2 : ProcedureReturn "Chimenea"
    Case 3 : ProcedureReturn "Un café rico"
    Case 4 : ProcedureReturn "Playa y olas"
    Case 5 : ProcedureReturn "Familia y gato"
    Case 6 : ProcedureReturn "Jardín de flores"
    Case 7 : ProcedureReturn "Cafetera italiana (moka)"
    Case 8 : ProcedureReturn "Ojo de Sauron"
  EndSelect
  ProcedureReturn ""
EndProcedure
Procedure.s Historia_Detalle(indice.i)
  Select indice
    Case 0 : ProcedureReturn "Árbol: luces animadas en la TFT."
    Case 1 : ProcedureReturn "Belén: los Reyes se acercan y adoran al Niño."
    Case 2 : ProcedureReturn "Chimenea: llamas y chispas junto al fuego."
    Case 3 : ProcedureReturn "Café: extracción, crema y vapor en la taza."
    Case 4 : ProcedureReturn "Playa: el mar y la espuma se mueven suavemente."
    Case 5 : ProcedureReturn "Familia: las niñas saltan y juegan con el gato naranja."
    Case 6 : ProcedureReturn "Jardín: las flores se abren y vuela una mariposa."
    Case 7 : ProcedureReturn "Moka: calienta el café, sirve una taza y asciende el vapor."
    Case 8 : ProcedureReturn "Ojo: iris de fuego y rayos, animación pixelada original calculada en el T-Dongle."
  EndSelect
  ProcedureReturn ""
EndProcedure
Procedure.s Historia_Preparar(*obj.ContenidoPantalla,indice.i)
  Select indice
    Case 0 : ProcedureReturn Imagen_Arbol(*obj)
    Case 1 : ProcedureReturn Imagen_Belen(*obj)
    Case 2 To 8 : ProcedureReturn Imagen_Historia(*obj,Mid(#TFT_TIPOS_HISTORIA,indice-1,1))
  EndSelect
  *obj\preparado=0
  ProcedureReturn "Historia desconocida."
EndProcedure
