; T-Dongle, versión 0. Cliente modular PureBasic 6.41 x64.
; Abre este archivo y conserva las carpetas hardware, librerias y aplicacion.
; Activa soporte de hilos en Opciones del compilador; Windows: modo usuario.
; F5 ejecuta el cliente. La bandeja permite crear un EXE con icono integrado.
; Este nombre de fuente principal no depende de la version del firmware.
; Consulta ../LEEME.txt para compilar y vincular por WiFi local.
EnableExplicit
#FUENTE_CLIENTE = #PB_Compiler_File
XIncludeFile "librerias/ContratoGenerado.pbi"
XIncludeFile "librerias/ProtocoloTD1.pbi"
XIncludeFile "librerias/SeguridadCanal.pbi"
XIncludeFile "hardware/EnlaceWifiWindows.pbi"
XIncludeFile "librerias/ComparacionMedidas.pbi"
XIncludeFile "librerias/CanalTD1.pbi"
XIncludeFile "hardware/PuertoWifi.pbi"
XIncludeFile "librerias/SesionTD1.pbi"
XIncludeFile "hardware/DescubrimientoUDP.pbi"
XIncludeFile "librerias/SeleccionRutas.pbi"
XIncludeFile "librerias/MapaTecladoES.pbi"
XIncludeFile "librerias/ValidacionTeclado.pbi"
XIncludeFile "librerias/Documentos.pbi"
XIncludeFile "librerias/ConfiguracionWifi.pbi"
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
XIncludeFile "aplicacion/EstadoAplicacion.pbi"
XIncludeFile "aplicacion/EstiloInterfaz.pbi"
XIncludeFile "aplicacion/RadarWifi.pbi"
XIncludeFile "aplicacion/Visualizacion.pbi"
XIncludeFile "aplicacion/AyudaVPN.pbi"
XIncludeFile "aplicacion/Interfaz.pbi"
XIncludeFile "aplicacion/Aplicacion.pbi"
Define aplicacion.AplicacionEstado
Puerto_ConfigurarWifi(@aplicacion\sesion\puerto)
Visualizacion_Iniciar(@aplicacion)
Aplicacion_Ejecutar(@aplicacion)

; IDE Options = PureBasic 6.41 (Windows - x64)
; EnableXP
; EnableThread
; EnableUser
