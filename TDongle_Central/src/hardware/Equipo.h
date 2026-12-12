#ifndef EQUIPO_H
#define EQUIPO_H

#include <Arduino.h>

// Configuracion comun del proyecto. Los pines reproducen la prueba funcional.
namespace Equipo {
constexpr char MODELO[] = "T-Dongle-S3";
constexpr uint8_t PIN_TFT_CS = 4;
constexpr uint8_t PIN_TFT_RST = 1;
constexpr uint8_t PIN_TFT_DC = 2;
constexpr uint8_t PIN_TFT_MOSI = 3;
constexpr uint8_t PIN_TFT_SCLK = 5;
constexpr uint8_t PIN_TFT_BL = 38;
constexpr uint8_t PIN_LED_DATA = 40;
constexpr uint8_t PIN_LED_CLK = 39;
constexpr uint8_t NUM_LEDS = 1;
constexpr uint8_t BRILLO_LED = 12;
constexpr uint8_t LUZ_ENCENDIDA = LOW;  // Logica inversa comprobada
constexpr uint8_t LUZ_APAGADA = HIGH;
constexpr uint32_t TIEMPO_AP = 60000UL;
constexpr uint32_t TIEMPO_CONEXION = 20000UL;
constexpr uint32_t TIEMPO_REINTENTO = 15000UL;
constexpr uint32_t TIEMPO_REINTENTO_AP = 5000UL;
constexpr uint32_t TIEMPO_REINICIO = 1200UL;
constexpr uint8_t MAX_INTENTOS = 3;
constexpr uint32_t INTERVALO_HTTP = 30000UL;
constexpr uint16_t TIEMPO_HTTP = 5000;
constexpr size_t MAX_RESPUESTA_HTTP = 2048;

// Introducir aqui el certificado CA PEM de tu servidor HTTPS.
// Mientras este vacio, el cliente HTTPS no realizara peticiones.
constexpr char CERTIFICADO_CA[] = "";
}

enum class EstadoDispositivo : uint8_t {
    CONFIGURACION, CONECTANDO, EN_LINEA, REINTENTO, ERROR_AP, REINICIO
};

#endif
