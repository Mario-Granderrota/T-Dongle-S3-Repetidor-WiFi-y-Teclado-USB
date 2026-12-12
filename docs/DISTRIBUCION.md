# Distribución y licencias

La versión 0 es la primera entrega de referencia. Se han unificado los identificadores de versión del firmware y del cliente, sin modificar sus algoritmos ni el formato de los mensajes. Se han añadido documentos, pruebas de host y vistas; el diagnóstico auxiliar solicita IP en lugar de usar valores predeterminados particulares.

El titular ha elegido MIT para su código propio y ha autorizado la publicación pública. La licencia de la raíz se aplica a sus aportaciones originales, documentación y recursos propios; excluye los archivos de terceros y sus adaptaciones, que mantienen sus términos. Los avisos completos existentes se conservan. Véase [PROCEDENCIA_TERCEROS.md](PROCEDENCIA_TERCEROS.md) para la comparación con fuentes oficiales.

| Biblioteca | Aviso incluido |
|---|---|
| Adafruit BusIO | MIT |
| Adafruit GFX | BSD de dos cláusulas |
| Adafruit ST7735/ST7789 | MIT (aviso en README incluido) |
| Adafruit DotStar | Cabecera LGPL-3.0-o-posterior; avisos GPL v3 y LGPL v3 incluidos |

Las cabeceras de los dos archivos DotStar incluidos y la documentación oficial declaran expresamente LGPL versión 3 o posterior. El archivo upstream `license.txt` contiene GPL v3; LGPL v3 es un complemento de GPL v3, no una sustitución de su texto. Ambos textos se conservan en `AVISOS_TERCEROS.txt`. La clasificación automática del repositorio no sustituye los avisos expresos de sus archivos.

El firmware utiliza DotStar y su cabecera adapta una ruta de inclusión a la estructura local. Esa adaptación permanece bajo LGPL-3.0-o-posterior; MIT se limita al código propio. Se entrega todo el código fuente presente en el proyecto, incluidas las bibliotecas incorporadas y las instrucciones de compilación. No se distribuyen ejecutables ni firmware precompilado en esta entrega.

Quien distribuya posteriormente un firmware combinado deberá cumplir LGPL v3, especialmente su sección 4: avisos, textos de licencia y las condiciones aplicables para permitir recombinar o reenlazar la aplicación con una versión modificada de la biblioteca, así como la información de instalación cuando proceda. El enlace estático no queda liberado de esas obligaciones por elegir MIT para la aplicación. También deberán revisarse el código fuente correspondiente, las otras dependencias del entorno de compilación y los términos del entorno PureBasic. No debe presentarse el conjunto como exclusivamente MIT.

No publicar diagnósticos personales, contraseñas, archivos .conf de VPN, volcados NVS, documentos particulares ni el vídeo original. Los recursos gráficos incluidos son procedimentales. Antes de publicar verificar también la denominación de escenas asociadas a obras ajenas; el nombre del proyecto no presupone afiliación con sus titulares.

## Referencias upstream

- https://github.com/adafruit/Adafruit_BusIO
- https://github.com/adafruit/Adafruit-GFX-Library
- https://github.com/adafruit/Adafruit-ST7735-Library
- https://github.com/adafruit/Adafruit_DotStar
- https://adafruit.github.io/Adafruit_DotStar/html/index.html

Esta nota documenta el alcance de las licencias y la entrega de fuentes. No acredita una compilación integral de destino ni una auditoría de todas sus dependencias.
