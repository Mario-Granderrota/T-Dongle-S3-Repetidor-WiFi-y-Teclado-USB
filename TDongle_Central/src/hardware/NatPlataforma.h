#pragma once
#include "../../ConfiguracionFirmware.h"
#include <esp_netif.h>
#if TD_NAPT_MULTIPLE
#include <esp_netif_net_stack.h>
#include <lwip/lwip_napt.h>
#if !(ESP_LWIP && IP_FORWARD && IP_NAPT)
#error El nucleo no incluye NAPT IPv4 de Espressif
#endif
#endif
namespace NatPlataforma {
#if TD_NAPT_MULTIPLE
// El contexto es sincrono: el puntero solo se utiliza en la tarea de lwIP.
// No se usa ip_napt_enable_no(), cuya desactivacion puede liberar la tabla global.
struct Peticion{esp_netif_t* interfaz;bool habilitar;};
inline esp_err_t ejecutar(void* contexto){auto& p=*static_cast<Peticion*>(contexto);
    auto* n=static_cast<struct netif*>(esp_netif_get_netif_impl(p.interfaz));
    if(!n)return ESP_FAIL;
    if(!p.habilitar&&!n->napt)return ESP_OK;
    if(!ip_napt_enable_netif(n,p.habilitar?1:0))return ESP_FAIL;
    return bool(n->napt)==p.habilitar?ESP_OK:ESP_FAIL;
}
#endif
inline esp_err_t ajustar(esp_netif_t* n,bool activar){if(!n)return ESP_FAIL;
#if TD_NAPT_MULTIPLE
    Peticion p{n,activar};return esp_netif_tcpip_exec(ejecutar,&p);
#else
    return activar?esp_netif_napt_enable(n):esp_netif_napt_disable(n);
#endif
}
}
