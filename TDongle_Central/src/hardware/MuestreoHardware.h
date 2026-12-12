#pragma once
#include <Arduino.h>
#include <math.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
namespace MuestreoHardware {
inline unsigned reinicio(){return unsigned(esp_reset_reason());}
struct Memoria {size_t libre;size_t bloqueMayor;};
inline Memoria memoria(){
    constexpr uint32_t capacidades=MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
    return {heap_caps_get_free_size(capacidades),heap_caps_get_largest_free_block(capacidades)};
}
// No recorrer el bloque mayor cuando solo se publica RAM libre.
inline size_t libre(){return heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);}
inline size_t mayorBloque(){return heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);}
inline size_t minimoLibre(){return heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);}
inline bool temperatura(int& decimas){
    const float t=temperatureRead();
    if(!isfinite(t)||t< -40||t>125)return false;
    decimas=int(t*10);return true;
}
}
