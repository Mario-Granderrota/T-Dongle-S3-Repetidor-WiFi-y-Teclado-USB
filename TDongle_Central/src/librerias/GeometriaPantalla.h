#pragma once
#include <stdint.h>
namespace GeometriaPantalla {
constexpr uint8_t ANCHO=160,ALTO=80,X=4,Y=5,COLUMNAS=26,FILAS=7;
struct Perfil{uint8_t columna,fila;bool bgr,invertir;};
constexpr Perfil perfiles[]={{26,1,true,true},{24,0,false,false},{26,1,true,false}};
inline bool valido(unsigned n,unsigned giro){return n<3&&giro<2;}
static_assert(X+COLUMNAS*6<=ANCHO&&Y+(FILAS-1)*10+8<=ALTO,"El texto debe quedar dentro del panel");
}
