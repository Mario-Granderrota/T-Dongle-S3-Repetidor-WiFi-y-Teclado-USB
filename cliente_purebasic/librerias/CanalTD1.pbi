; E/S: la instancia es el primer argumento. Tabla solo en la frontera de hardware.
EnableExplicit
Prototype.b Puerto_Abrir(*obj,nombre.s)
Prototype Puerto_Cerrar(*obj)
Prototype.i Puerto_Disponible(*obj)
Prototype.i Puerto_Leer(*obj,*datos,n.i)
Prototype.i Puerto_Escribir(*obj,*datos,n.i)
Structure CanalTD1
  error.s
  abrir.Puerto_Abrir
  cerrar.Puerto_Cerrar
  disponible.Puerto_Disponible
  leer.Puerto_Leer
  escribir.Puerto_Escribir
  identificador.i
  abierto.b
  red.b
  rx.a[2048]
  posicion.i
  cantidad.i
EndStructure
