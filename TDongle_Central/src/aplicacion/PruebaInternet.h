#pragma once
#include <WiFi.h>
#include <esp_netif.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <lwip/sockets.h>
#include <lwip/netdb.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <atomic>
// Diagnostico IPv4 voluntario. No cambia rutas, DNS, perfiles ni NAT.
// La tarea evita bloquear el bucle USB/pantalla mientras se resuelve DNS.
class PruebaInternet {
    enum Estado : uint8_t {SIN, CURSO, TCP_DNS, TCP_SOLO, DNS_SOLO, NINGUNO, CAMBIO, ERROR_TAREA};
    std::atomic<uint8_t> estado{SIN};
    std::atomic<bool> invalidada{false};
    uint32_t ip=0, puerta=0;bool usb=false;
    uint32_t serie=0, tcpMs=0, dnsMs=0;
    int64_t finalUs=0;
    static uint32_t msDesde(int64_t inicio){
        const int64_t dt=esp_timer_get_time()-inicio;
        return dt<=0?0u:dt/1000>600000?600000u:uint32_t(dt/1000);
    }
    bool ruta() const {
        if(usb){
            if(invalidada.load())return false;
            auto* net=esp_netif_get_default_netif();esp_netif_ip_info_t info{};
            return net&&esp_netif_get_ip_info(net,&info)==ESP_OK&&info.ip.addr==ip&&info.gw.addr==puerta;
        }
        auto* sta=esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        return sta && esp_netif_get_default_netif()==sta && WiFi.status()==WL_CONNECTED &&
               uint32_t(WiFi.localIP())==ip && uint32_t(WiFi.gatewayIP())==puerta;
    }
    static bool tcp(uint32_t origen){
        int fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);if(fd<0)return false;
        sockaddr_in local{};local.sin_family=AF_INET;local.sin_addr.s_addr=origen;
        sockaddr_in remoto{};remoto.sin_family=AF_INET;remoto.sin_port=htons(443);remoto.sin_addr.s_addr=htonl(0x01010101u);
        bool ok=false;
        if(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)==0 && fcntl(fd,F_SETFL,O_NONBLOCK)==0){
            int r=connect(fd,reinterpret_cast<sockaddr*>(&remoto),sizeof remoto);
            if(r==0)ok=true;
            else if(errno==EINPROGRESS){
                fd_set salida;FD_ZERO(&salida);FD_SET(fd,&salida);timeval plazo{4,0};
                int listo=select(fd+1,nullptr,&salida,nullptr,&plazo);
                if(listo>0){int error=0;socklen_t tamano=sizeof error;ok=getsockopt(fd,SOL_SOCKET,SO_ERROR,&error,&tamano)==0&&error==0;}
            }
        }
        close(fd);return ok;
    }
    static void tarea(void* contexto){
        auto& p=*static_cast<PruebaInternet*>(contexto);
        Estado resultado=CAMBIO;
        if(!p.invalidada.load()&&p.ruta()){
            const int64_t inicioTcp=esp_timer_get_time();
            const bool conexion=tcp(p.ip);
            p.tcpMs=msDesde(inicioTcp);
            if(!p.invalidada.load()&&p.ruta()){
                addrinfo criterio{};criterio.ai_family=AF_INET;criterio.ai_socktype=SOCK_STREAM;addrinfo* datos=nullptr;
                const int64_t inicioDns=esp_timer_get_time();
                const bool dns=getaddrinfo("example.com",nullptr,&criterio,&datos)==0&&datos!=nullptr;
                p.dnsMs=msDesde(inicioDns);
                if(datos)freeaddrinfo(datos);
                if(!p.invalidada.load()&&p.ruta())resultado=conexion?(dns?TCP_DNS:TCP_SOLO):(dns?DNS_SOLO:NINGUNO);
            }
        }
        p.finalUs=esp_timer_get_time();
        p.estado.store(resultado);vTaskDelete(nullptr);
    }
public:
    struct Medicion { uint32_t id=0,tcp=0,dns=0,edad=0; };
    // Solo se publican pruebas finalizadas y pertenecientes a la ruta vigente.
    Medicion medicion(bool entrada,bool viaUSB=false,uint32_t direccion=0,uint32_t gateway=0)const{
        const auto e=estado.load();
        if(e<TCP_DNS||e>NINGUNO||invalidada.load()||!entrada||usb!=viaUSB||
           (usb&&(ip!=direccion||puerta!=gateway))||!ruta())return {};
        return {serie,tcpMs,dnsMs,msDesde(finalUs)};
    }
    bool iniciar(bool viaUSB=false,uint32_t direccion=0,uint32_t gateway=0){
        if(estado.load()==CURSO)return false;
        usb=viaUSB;ip=viaUSB?direccion:uint32_t(WiFi.localIP());puerta=viaUSB?gateway:uint32_t(WiFi.gatewayIP());
        invalidada.store(false);
        if(!ip||!puerta||!ruta()){estado.store(CAMBIO);return false;}
        if(++serie==0)++serie;
        tcpMs=dnsMs=0;finalUs=0;
        invalidada.store(false);estado.store(CURSO);
        if(xTaskCreate(tarea,"td-internet",6144,this,1,nullptr)!=pdPASS){estado.store(ERROR_TAREA);return false;}
        return true;
    }
    void observar(bool entrada,bool viaUSB=false,uint32_t direccion=0,uint32_t gateway=0){
        if(estado.load()!=SIN&&(!entrada||usb!=viaUSB||(usb&&(ip!=direccion||puerta!=gateway))||!ruta()))invalidada.store(true);
    }
    const char* texto(bool entrada,bool viaUSB=false,uint32_t direccion=0,uint32_t gateway=0)const{
        switch(estado.load()){
            case SIN:return "SIN_PRUEBA";
            case CURSO:return "EN_CURSO";
            case CAMBIO:return "RUTA_CAMBIO";
            case ERROR_TAREA:return "ERROR_TAREA";
            default:break;
        }
        if(invalidada.load()||!entrada||usb!=viaUSB||(usb&&(ip!=direccion||puerta!=gateway))||!ruta())return "RUTA_CAMBIO";
        switch(estado.load()){
            case TCP_DNS:return "TCP_OK_DNS_OK";
            case TCP_SOLO:return "TCP_OK_DNS_FALLO";
            case DNS_SOLO:return "TCP_FALLO_DNS_OK";
            case NINGUNO:return "TCP_FALLO_DNS_FALLO";
            default:return "SIN_PRUEBA";
        }
    }
};
