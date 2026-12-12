#pragma once
#include "ContratoGenerado.h"
// RED-04: dato publico no autenticado, nunca permiso ni prueba de identidad.
// Prefijo experimental local 02:54:44, NO OUI IEEE asignado. Solo laboratorio.
// Formato: prefijo[9], flags[1], IPv4 LAN[4], IPv4 AP[4]. Sin claves ni texto HID.
namespace AnuncioTD {
inline void construir(uint8_t (&salida)[ContratoComun::IE_LONGITUD],bool origen,bool nat,bool hid,uint32_t lan,uint32_t ap){
    memcpy(salida,ContratoComun::IE_PREFIJO,sizeof ContratoComun::IE_PREFIJO);
    salida[9]=(origen?1:0)|(nat?2:0)|(hid?4:0);
    for(unsigned i=0;i<4;++i){salida[10+i]=uint8_t(lan>>(8*i));salida[14+i]=uint8_t(ap>>(8*i));}
}
}
