#pragma once
#include <stdint.h>
// Adaptador exclusivo de hardware. No recibe texto, comandos ni paquetes WiFi.
class TecladoHID final {
    bool iniciado_=false;
public:
    bool iniciar();
    bool disponible() const;
    bool listo() const;
    bool enviar(uint8_t modificador,uint8_t tecla);
};
