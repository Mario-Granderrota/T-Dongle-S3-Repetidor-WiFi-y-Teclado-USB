#pragma once
#include <random>
#include <cstdint>
// SOLO pruebas reproducibles de host, nunca para produccion.
inline uint32_t esp_random(){static std::mt19937 motor(5781);return motor();}
