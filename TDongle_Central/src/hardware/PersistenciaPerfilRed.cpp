#include <Arduino.h>
#include "../librerias/PerfilRed.h"
#include <Preferences.h>
#include <stddef.h>
#include <string.h>

namespace {
constexpr uint32_t VERSION = 1;
constexpr char ESPACIO[] = "tdusb";
constexpr char CLAVE[] = "perfil";
uint32_t huella(const PerfilRed& perfil) {
    // Comprobacion de integridad, no autenticacion criptografica.
    const auto* bytes = reinterpret_cast<const uint8_t*>(&perfil);
    uint32_t valor = 2166136261u;
    for (size_t i = 0; i < offsetof(PerfilRed, verificacion); ++i) {
        valor ^= bytes[i];
        valor *= 16777619u;
    }
    return valor;
}
bool textoValido(const char* texto, size_t capacidad, size_t minimo,
                 bool clave) {
    const char* fin = static_cast<const char*>(memchr(texto, 0, capacidad));
    if (!fin || size_t(fin - texto) < minimo) return false;
    for (const char* p = texto; p < fin; ++p) {
        unsigned char c = static_cast<unsigned char>(*p);
        if (c < 32 || c == 127 || (clave && c > 126)) return false;
    }
    return true;
}
bool leer(Preferences& memoria, PerfilRed& perfil) {
    memset(&perfil, 0, sizeof(perfil));
    return memoria.getBytesLength(CLAVE) == sizeof(perfil)
        && memoria.getBytes(CLAVE, &perfil, sizeof(perfil)) == sizeof(perfil)
        && AlmacenRed::validar(perfil)
        && perfil.verificacion == huella(perfil);
}
}

bool AlmacenRed::validar(const PerfilRed& p) {
    return p.version == VERSION
        && textoValido(p.ssidEntrada, sizeof(p.ssidEntrada), 1, false)
        && textoValido(p.ssidSalida, sizeof(p.ssidSalida), 1, false)
        && textoValido(p.claveEntrada, sizeof(p.claveEntrada), 8, true)
        && textoValido(p.claveSalida, sizeof(p.claveSalida), 8, true)
        && (strcmp(p.ssidEntrada, p.ssidSalida) != 0 || !strcmp(p.claveEntrada,p.claveSalida));
}
bool AlmacenRed::cargar(PerfilRed& perfil) {
    Preferences memoria;
    if (!memoria.begin(ESPACIO, true)) return false;
    bool ok = leer(memoria, perfil);
    memoria.end();
    return ok;
}
bool AlmacenRed::iguales(const PerfilRed& a,const PerfilRed& b) {
    return validar(a)&&validar(b)&&a.version==b.version
        && !strcmp(a.ssidEntrada,b.ssidEntrada)&&!strcmp(a.claveEntrada,b.claveEntrada)
        && !strcmp(a.ssidSalida,b.ssidSalida)&&!strcmp(a.claveSalida,b.claveSalida);
}
bool AlmacenRed::guardar(const PerfilRed& perfil) {
    if (!validar(perfil)) return false;
    PerfilRed nuevo{};
    // Copiar solo campos definidos; la representacion queda normalizada.
    memset(&nuevo, 0, sizeof(nuevo));
    nuevo.version = VERSION;
    strcpy(nuevo.ssidEntrada, perfil.ssidEntrada);
    strcpy(nuevo.claveEntrada, perfil.claveEntrada);
    strcpy(nuevo.ssidSalida, perfil.ssidSalida);
    strcpy(nuevo.claveSalida, perfil.claveSalida);
    nuevo.verificacion = huella(nuevo);
    Preferences memoria;
    if (!memoria.begin(ESPACIO, false)) return false;
    PerfilRed anterior{};
    bool ok = leer(memoria, anterior) && memcmp(&anterior, &nuevo, sizeof(nuevo)) == 0;
    if (!ok) {
        ok = memoria.putBytes(CLAVE, &nuevo, sizeof(nuevo)) == sizeof(nuevo)
          && leer(memoria, anterior)
          && memcmp(&anterior, &nuevo, sizeof(nuevo)) == 0;
    }
    memoria.end();
    return ok;
}
