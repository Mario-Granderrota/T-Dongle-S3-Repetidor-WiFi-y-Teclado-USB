#pragma once
#include <lwip/sockets.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "../librerias/ContratoGenerado.h"
// Descubrimiento publico, sin PIN ni credenciales. Un datagrama por paso.
class DescubridorUDP final {
    int fd=-1;uint32_t ultima=0;
public:
    void paso(bool disponible,uint32_t ap,uint32_t lan,uint32_t mascara){
        if(!disponible){if(fd>=0)close(fd);fd=-1;return;}
        if(fd<0){
            fd=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);if(fd<0)return;
            int uno=1;setsockopt(fd,SOL_SOCKET,SO_REUSEADDR,&uno,sizeof uno);
            const int banderas=fcntl(fd,F_GETFL,0);
            if(banderas<0||fcntl(fd,F_SETFL,banderas|O_NONBLOCK)<0){close(fd);fd=-1;return;}
            sockaddr_in local{};local.sin_family=AF_INET;local.sin_port=htons(41730);local.sin_addr.s_addr=INADDR_ANY;
            if(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)<0){close(fd);fd=-1;}return;
        }
        char recibido[80];sockaddr_in remoto{};socklen_t n=sizeof remoto;
        const int l=recvfrom(fd,recibido,sizeof recibido-1,0,reinterpret_cast<sockaddr*>(&remoto),&n);
        if(l!=43)return;
        recibido[l]=0;if(strncmp(recibido,"TD8 BUSCAR ",11))return;
        for(unsigned i=11;i<43;++i)if(!((recibido[i]>='0'&&recibido[i]<='9')||(recibido[i]>='A'&&recibido[i]<='F')))return;
        const uint32_t src=ntohl(remoto.sin_addr.s_addr),m=0xffffff00u;
        const bool enAP=ap&&(src&m)==(ntohl(ap)&m),enLAN=lan&&mascara&&(src&ntohl(mascara))==(ntohl(lan)&ntohl(mascara));
        if(!enAP&&!enLAN)return;
        const uint32_t ip=enAP?ap:lan;const auto* b=reinterpret_cast<const uint8_t*>(&ip);char salida[160];
        const int escritos=snprintf(salida,sizeof salida,"TD8 AQUI %s FW=" TD_VERSION " IP=%u.%u.%u.%u TCP=41731",recibido+11,b[0],b[1],b[2],b[3]);
        if(escritos>0&&size_t(escritos)<sizeof salida)sendto(fd,salida,size_t(escritos),0,reinterpret_cast<sockaddr*>(&remoto),n);
    }
};
