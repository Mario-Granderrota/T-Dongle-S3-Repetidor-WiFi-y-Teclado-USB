#include "ServidorTcp.h"
#include <lwip/sockets.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
namespace {
bool noBloqueante(int fd){int banderas=fcntl(fd,F_GETFL,0);return banderas>=0&&fcntl(fd,F_SETFL,banderas|O_NONBLOCK)==0;}
bool espera(){return errno==EAGAIN||errno==EWOULDBLOCK||errno==EINTR;}
}
void ServidorTcp::cerrarCliente(){if(cliente>=0)close(cliente);cliente=-1;}
void ServidorTcp::cerrar(){cerrarCliente();if(escucha>=0)close(escucha);escucha=-1;}
bool ServidorTcp::abrir(uint32_t ip,uint16_t puerto){
    if(abierto()||!ip)return false;
    escucha=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if(escucha<0)return false;
    const int reutilizar=1;
    setsockopt(escucha,SOL_SOCKET,SO_REUSEADDR,&reutilizar,sizeof reutilizar);
    sockaddr_in local{};local.sin_family=AF_INET;local.sin_port=htons(puerto);local.sin_addr.s_addr=ip;
    if(!noBloqueante(escucha)||bind(escucha,reinterpret_cast<sockaddr*>(&local),sizeof local)<0||listen(escucha,1)<0){cerrar();return false;}
    return true;
}
int ServidorTcp::aceptar(uint32_t ip,uint32_t mascara){
    if(!abierto()||conectado())return 0;
    sockaddr_in origen{};socklen_t n=sizeof origen;
    int fd=accept(escucha,reinterpret_cast<sockaddr*>(&origen),&n);
    if(fd<0)return espera()?0:-1;
    // Filtro por subred, NO autenticacion de identidad.
    if((ntohl(origen.sin_addr.s_addr)&mascara)!=(ntohl(ip)&mascara)||!noBloqueante(fd)){close(fd);return 0;}
    const int uno=1;setsockopt(fd,IPPROTO_TCP,TCP_NODELAY,&uno,sizeof uno);
    cliente=fd;return 1;
}
int ServidorTcp::leer(uint8_t* datos,size_t cap){
    if(!conectado()||!datos||!cap)return -1;
    const int n=recv(cliente,datos,cap,0);
    return n>0?n:n<0&&espera()?0:-1;
}
int ServidorTcp::escribir(const char* datos,size_t n){
    if(!conectado()||!datos||!n)return -1;
    const int escritos=send(cliente,datos,n,0);
    return escritos>0?escritos:escritos<0&&espera()?0:-1;
}
