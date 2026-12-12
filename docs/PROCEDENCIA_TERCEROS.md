# Procedencia de bibliotecas incluidas

Comparación realizada el 12 de diciembre de 2026 con fuentes oficiales de Adafruit. Se identifica la correspondencia del contenido, no el historial original de descarga del autor. Solo se incluyen los archivos necesarios del proyecto; no se actualizan bibliotecas ni se modifica su comportamiento en esta publicación.

| Carpeta local | Versión de referencia | Commit upstream comparado | Resultado |
|---|---|---|---|
| `Adafruit_BusIO` | 1.17.4 | `3b8364267c3ee6e16bad91bc2101aefbd5b5915f` | Los tres archivos incluidos coinciden byte a byte. |
| `Adafruit_DotStar` | 1.2.5 | `0acd031b27ace1df0222c66991ee3a4bac806313` | CPP idéntico; cabecera con una ruta de inclusión adaptada. |
| `Adafruit_GFX_Library` | 1.12.6 | `ac6d7c3869a693d406f77b9bfcd486b0673169f0` | Seis archivos idénticos; cabecera con dos rutas de inclusión adaptadas. |
| `Adafruit_ST7735_and_ST7789_Library` | 1.12.0 | `d568339f957380ceb05dda57f6712c2704a6394f` | Tres archivos idénticos; `Adafruit_ST77xx.h` con tres rutas de inclusión adaptadas. |

## Adaptaciones presentes en el paquete recibido

Se registra aquí su existencia el 12 de diciembre de 2026; no se atribuye esa fecha a la modificación original. Las adaptaciones conservan la licencia de la biblioteca correspondiente.

- `Adafruit_DotStar.h`: `Adafruit_SPIDevice.h` se referencia mediante `../Adafruit_BusIO/Adafruit_SPIDevice.h`.
- `Adafruit_GFX.h`: `Adafruit_I2CDevice.h` y `Adafruit_SPIDevice.h` se referencian mediante `../Adafruit_BusIO/`.
- `Adafruit_ST77xx.h`: `Adafruit_GFX.h`, `Adafruit_SPITFT.h` y `Adafruit_SPITFT_Macros.h` se referencian mediante `../Adafruit_GFX_Library/`.

## Licencias

Se mantienen intactos los avisos originales en las fuentes y el archivo [AVISOS_TERCEROS.txt](../TDongle_Central/AVISOS_TERCEROS.txt): BusIO MIT; GFX BSD de dos cláusulas; ST7735/ST7789 MIT; DotStar LGPL-3.0-o-posterior, con los textos GPL v3 y LGPL v3 conservados. La licencia MIT de la raíz no relicencia esos archivos ni sus adaptaciones.

DotStar declara LGPL versión 3 o posterior en ambas cabeceras de licencia de sus archivos CPP y H. Su documentación oficial coincide. El texto GPL v3 que acompaña a LGPL v3 no convierte por sí solo todos los archivos de la biblioteca en GPL exclusiva. La distribución futura de firmware combinado debe atender a las obligaciones LGPL indicadas en [DISTRIBUCION.md](DISTRIBUCION.md).

## Referencias reproducibles

- [BusIO 1.17.4](https://github.com/adafruit/Adafruit_BusIO/tree/3b8364267c3ee6e16bad91bc2101aefbd5b5915f)
- [DotStar 1.2.5](https://github.com/adafruit/Adafruit_DotStar/tree/0acd031b27ace1df0222c66991ee3a4bac806313)
- [GFX 1.12.6](https://github.com/adafruit/Adafruit-GFX-Library/tree/ac6d7c3869a693d406f77b9bfcd486b0673169f0)
- [ST7735/ST7789 1.12.0](https://github.com/adafruit/Adafruit-ST7735-Library/tree/d568339f957380ceb05dda57f6712c2704a6394f)
- [Documentación oficial DotStar y declaración LGPL](https://adafruit.github.io/Adafruit_DotStar/html/index.html)
