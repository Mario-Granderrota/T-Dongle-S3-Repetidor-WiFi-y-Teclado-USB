# T-Dongle S3 como repetidor WiFi y teclado USB

**Repetidor WiFi avanzado y teclado USB remoto** · Arduino C++ + PureBasic · Versión 0

## ¿Por qué este proyecto?

En casa tengo un ordenador en una habitación a la que no llega bien la cobertura WiFi del router. Necesitaba llevarle Internet y, ya puestos, quería que el repetidor fuese capaz de ajustar su potencia y mostrar cómo están funcionando los enlaces.

En otra habitación tengo un ordenador que prefiero mantener desconectado de Internet. A veces quiero trasladar a él textos largos, ideas elaboradas o código que he preparado con ayuda de la IA. Reescribir todo eso a mano no resulta especialmente apetecible. Cuando conecto el T-Dongle por USB a ese ordenador, se comporta como un teclado: recibe el texto desde el cliente PureBasic de otro equipo y lo escribe en el editor que tenga abierto, previa confirmación con el botón físico. El ordenador receptor no necesita conexión a Internet ni instalar el cliente.

Dos problemas bastante corrientes y un pequeño dispositivo para resolverlos. Al final he trabajado bastante para poder hacer mejor el vago. Y, de paso, me lo he pasado bien programando.

## Qué hace

- **Repetidor WiFi IPv4 con NAT:** funcionamiento autónomo, control por el AP del T-Dongle o por la red local del router, radar de cobertura RSSI e historial.
- **Gestión energética:** potencia de emisión adaptativa, reposo, rearme mediante BOOT y protección térmica con histéresis.
- **Teclado USB HID:** escritura de textos y documentos desde PureBasic, con distribución española, validación previa y autorización física. El T-Dongle conserva su propio enlace WiFi; no se presenta al ordenador receptor como adaptador de red ni necesita que este tenga Internet. Esta función no constituye una garantía de aislamiento de seguridad.
- **Control local autenticado y cifrado:** protocolo TD1, propietario único y recuperación de sesión.
- **Pantalla TFT y LED:** mensajes, imágenes, brillo regulable e historias animadas. También incorpora diagnóstico de red, selección de origen TCP y ayuda para VPN.

## Un solo botón, muchas posibilidades

El T-Dongle tiene un único botón de manejo, BOOT. Hemos procurado sacarle partido: un clic abre el menú desde la pantalla inicial; dentro del menú, un clic avanza, dos clics seleccionan y una pulsación larga permite retroceder. También se utiliza para autorizar la escritura USB, cancelar operaciones o rearmar la búsqueda de conexión, según el contexto. Al principio hay que acostumbrarse un poco, pero se puede manejar el dispositivo con bastante comodidad sin añadir ningún botón.

## Filosofía de programación

La idea es llevar una organización orientada a objetos a una programación de base procedimental: separar hardware, librerías y aplicación, delimitar responsabilidades y mantener explícitos los estados y los recursos. Hay cierta influencia de los motores de videojuegos en la forma de actualizar la pantalla, reutilizar componentes y evitar trabajo gráfico innecesario, buscando mejorar tanto el rendimiento como el aspecto visual.

No se trata de complicar el código para hacerlo parecer más sofisticado, sino de aprovechar mejor un dispositivo pequeño. Los fondos se transfieren una vez y las historias se animan localmente, actualizando por filas las zonas que cambian, sin un segundo framebuffer propio ni transmisión continua de vídeo.

Estoy bastante orgulloso de lo bien que ha acabado funcionando un proyecto tan pequeño. Empezó para resolver dos necesidades de casa y ha terminado dando bastante más juego del que esperaba.

### Un pequeño extra: las animaciones

Una chimenea, una cafetera italiana, un belén, una familia con su gato y un ojo de fuego procedimental son algunos de los salvapantallas que han ido apareciendo durante el desarrollo. No son la finalidad del proyecto, pero ya que tenemos pantalla y LED, ¿por qué no aprovecharlos? El catálogo completo conserva las nueve historias.

[Ver una selección de las animaciones](docs/ANIMACIONES.md).

## Arquitectura

```text
T-Dongle-S3-Repetidor-WiFi-y-Teclado-USB/
├── TDongle_Central/       # firmware Arduino
│   ├── TDongle_Central.ino
│   ├── partitions.csv
│   └── src/
│       ├── aplicacion/
│       ├── librerias/
│       ├── hardware/
│       └── terceros/
├── cliente_purebasic/     # cliente de escritorio
│   ├── TDongle.pb
│   ├── aplicacion/
│   ├── librerias/
│   └── hardware/
├── herramientas/          # diagnóstico y generación de vistas
├── pruebas/               # ensayos de host
└── docs/                  # imágenes y notas de distribución
```

## Instalación

### Firmware

Abrir `TDongle_Central/TDongle_Central.ino` en Arduino IDE. Configuración de referencia del proyecto: paquete esp32 de Espressif 4.0.0, placa ESP32S3 Dev Module, flash 16 MB QIO 80 MHz, CPU 80 MHz (WiFi), particiones Custom, USB-OTG (TinyUSB), CDC/MSC/DFU al arranque desactivados, PSRAM desactivada, borrado completo de flash desactivado, carga UART0 / Hardware CDC a 115200. Verificar que la placa y las opciones corresponden al dispositivo físico; no son universales para otros ESP32-S3.

### Cliente

Abrir `cliente_purebasic/TDongle.pb` con PureBasic 6.41 x64, activar soporte de hilos y compilar (F5). Se ha comprobado el backend C en Linux/Qt; Windows es la plataforma objetivo para las funciones Native WLAN. No se distribuye el compilador PureBasic. Los recursos RGB565 incluidos son necesarios.

Consultar [LEEME.txt](LEEME.txt) para el uso completo, configuración, límites de energía, recuperación y controles físicos.

## Conexión y VPN

Mantener el T-Dongle encendido, conectado a la red, y utilizar el cliente para vincular mediante BOOT. Puertos locales: UDP 41730 (descubrimiento) y TCP 41731 (control). No exponerlos directamente a Internet. Si la difusión está bloqueada, usar la IP actual de la TFT.

En WireGuard para Windows, si se autoriza el acceso local y no se exige el bloqueo estricto fuera del túnel, puede ensayarse esta alternativa para un túnel completo IPv4:

```ini
AllowedIPs = 0.0.0.0/2, 64.0.0.0/2, 128.0.0.0/2, 192.0.0.0/2
```

Esta variante permitió detectar el T-Dongle en una prueba real. No garantiza compatibilidad universal. Desactiva el bloqueo especial asociado a /0 cuando no hay otros /0 y puede permitir fugas IPv4, IPv6 o DNS. No utilizar si la política de seguridad exige mantener el kill switch. El programa no cambia la VPN, el firewall ni las rutas. Véase [documentación de WireGuard](https://git.zx2c4.com/wireguard-windows/about/docs/netquirk.md).

Para diagnóstico, cerrar el cliente y ejecutar `herramientas/DiagnosticoVPN.ps1` indicando las IP actuales de destino y origen. No lee credenciales ni ejecuta órdenes autenticadas.

## Validación y límites

Esta es la primera versión de referencia (0). El firmware anuncia `FW=0`; el formato del protocolo de control sigue siendo TD1 (`PROTO=1`) y el descubrimiento TD8. Utiliza el firmware y el cliente de esta misma versión. Las compilaciones experimentales anteriores no superarán la comprobación de versión. Se han repetido las dos baterías de host con la versión 0, sin cambios en los algoritmos. Se han realizado pruebas host de gráficos, energía, PWM, criptografía y transporte, con dobles para algunas API del hardware y de Windows. Los scripts se incluyen en [pruebas/](pruebas/LEEME.txt). No equivalen a una certificación ni a una auditoría de seguridad independiente. La compilación integral de destino ESP32-S3 y Windows y las mediciones físicas prolongadas requieren validación adicional. RSSI y potencia solicitada no son mediciones directas de distancia o consumo.

## Licencias y distribución

**El código propio se publica bajo la licencia [MIT](LICENSE).** Esta licencia no sustituye las de las bibliotecas de terceros incluidas en `TDongle_Central/src/terceros/`, que conservan sus autores y términos: MIT, BSD de dos cláusulas y LGPL-3.0-o-posterior para DotStar. El firmware utiliza DotStar; el conjunto no debe describirse como exclusivamente MIT. Se distribuye el código fuente, sin ejecutables ni firmware precompilado. Consultar [AVISOS_TERCEROS.txt](TDongle_Central/AVISOS_TERCEROS.txt) y [notas de distribución](docs/DISTRIBUCION.md).

No incluye claves, perfiles VPN, volcados NVS ni registros de redes personales.

## Autoría

Proyecto independiente de **Mario-Granderrota**, desarrollado con asistencia de inteligencia artificial. Concepción, dirección técnica y pruebas físicas propias; implementación, documentación y pruebas de host realizadas con asistencia de IA. No afiliado al fabricante.

---

**English summary:** A small home project combining an advanced Wi-Fi repeater and a remote USB HID keyboard for a computer that is intentionally kept offline. Arduino C++ firmware for the ESP32-S3 and a PureBasic desktop client, with adaptive power, thermal management, authenticated local control and a few procedural screen animations for fun. See the installation and validation notes above.
