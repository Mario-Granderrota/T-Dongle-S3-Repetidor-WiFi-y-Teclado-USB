#pragma once
#include <stdint.h>

struct PerfilRed {
    uint32_t version;
    char ssidEntrada[33];
    char claveEntrada[64];
    char ssidSalida[33];
    char claveSalida[64];
    uint32_t verificacion;
};

namespace AlmacenRed {
    bool cargar(PerfilRed& perfil);
    bool validar(const PerfilRed& perfil);
    bool iguales(const PerfilRed& a, const PerfilRed& b);
    bool guardar(const PerfilRed& perfil);
}
