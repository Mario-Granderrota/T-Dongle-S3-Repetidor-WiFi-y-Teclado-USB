; Ayuda local, independiente de la red, del proveedor y del estado de la sesion.
#VPN_WIREGUARD_IPV4 = "AllowedIPs = 0.0.0.0/2, 64.0.0.0/2, 128.0.0.0/2, 192.0.0.0/2"
Procedure.s AyudaVPN_Texto()
  Protected texto.s
  texto="ACCESO LOCAL CON CUALQUIER VPN"+#CRLF$+#CRLF$
  texto+"El control del T-Dongle necesita acceso IPv4 local (TCP 41731 y UDP 41730 para descubrir). La VPN puede permitirlo, alterar las rutas o bloquearlo por seguridad. Busca en sus opciones Permitir LAN, acceso a red local o una excepción autorizada. El cliente no modifica la VPN, las rutas ni el cortafuegos."+#CRLF$+#CRLF$
  texto+"WIREGUARD OFICIAL PARA WINDOWS"+#CRLF$
  texto+"Si usas un túnel completo IPv4 con un solo peer y AllowedIPs = 0.0.0.0/0, el bloqueo especial de tráfico ajeno al túnel puede impedir el control incluso con una ruta WiFi correcta. Si aceptas prescindir de ese bloqueo y no existe una política que lo exija, puedes probar los cuatro prefijos /2 de abajo. Cubren todo IPv4 y permiten que las rutas locales más específicas prevalezcan. Esta variante fue comprobada para la detección del T-Dongle en un equipo real."+#CRLF$
  texto+"1. Desactiva el túnel y guarda una copia del perfil en lugar seguro."+#CRLF$
  texto+"2. Edita solo AllowedIPs del peer si su configuración original es un túnel completo IPv4; conserva claves, direcciones, DNS y Endpoint. No sustituyas perfiles de túnel dividido ni otros prefijos IPv6 sin revisar sus requisitos."+#CRLF$
  texto+"3. Guarda, activa y comprueba la salida VPN y el control local. Si persiste un /0 o el proveedor impone su propio filtro, esta alternativa puede no funcionar."+#CRLF$+#CRLF$
  texto+"SEGURIDAD: los /2 eliminan el kill switch especial de WireGuard para un perfil IPv4 de un peer sin otros /0. Puede salir tráfico fuera de la VPN si se cae el túnel o por rutas más específicas, IPv6 o DNS. No es una garantía de privacidad. Si necesitas bloqueo estricto, utiliza excepciones autorizadas del proveedor o una arquitectura distinta; no desactives la protección obligatoria."+#CRLF$+#CRLF$
  texto+"SI NO LOCALIZA EL T-DONGLE"+#CRLF$
  texto+"Enciende el dispositivo. Verifica su IP actual en la TFT. En Conexión, introduce esa IP y marca Usar IP indicada (sin buscar). Deja IP local vacía inicialmente; si es necesario, indica la IP física del PC en esa subred. Con el cliente cerrado, PowerShell: Test-NetConnection <IP del T-Dongle> -Port 41731 (sustituye el marcador por la IP real). Si falla solo con VPN, revisa su política de LAN. La selección de interfaz no vence un bloqueo del cortafuegos. El acceso sigue requiriendo vinculación."+#CRLF$+#CRLF$
  texto+"Referencia oficial: https://git.zx2c4.com/wireguard-windows/about/docs/netquirk.md"
  ProcedureReturn texto
EndProcedure
