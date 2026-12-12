#pragma once
#define TD_USB_NCM 0
#define TD_NAPT_MULTIPLE 0

// Cambia a 0 y recompila para comparar con el SPI por software anterior.
#define TD_TFT_SPI_HARDWARE 1
// Arduino 4.0: conserva los 8 RX DMA y 8 TX estaticos del SDK (antes: 4 RX).
// Cambia a 0 para un ensayo comparativo; un fallo de inicio usa modo dinamico.
#define TD_WIFI_BUFFERS_ESTATICOS 1
