#include "aplicacion/MonitorWifi.h"
#include <lwip/sockets.h>
#include <unistd.h>
#include <cassert>
#include <cstdio>
#include <cstring>
static const uint32_t ip=htonl(0x7f000001u);
static void atender(void* c,Contrato::Orden& o,uint32_t ahora){
    auto& m=*static_cast<MonitorWifi*>(c);
    if(!strcmp(o.verbo,"HOLA"))m.sesion().abrir(ahora);
    m.responder(o.id,true,"OK_PRUEBA");
}
static void paso(MonitorWifi& m,uint32_t t,bool propietario=false){m.paso(ip,t,&m,atender,0,propietario);}
static int abrir(MonitorWifi& m,uint32_t t){
    paso(m,t);assert(m.escuchando());
    int fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);assert(fd>=0);
    sockaddr_in d{};d.sin_family=AF_INET;d.sin_port=htons(ContratoComun::PUERTO_MONITOR);d.sin_addr.s_addr=ip;
    assert(connect(fd,reinterpret_cast<sockaddr*>(&d),sizeof d)==0);
    paso(m,t);assert(m.conexion());return fd;
}
static void hola(MonitorWifi& m,int fd,uint32_t t,bool propietario=false){
    constexpr char cmd[]="TD1 1 HOLA\n";
    assert(send(fd,cmd,sizeof cmd-1,0)==sizeof cmd-1);paso(m,t,propietario);paso(m,t+1,propietario);
    char respuesta[100]{};const auto n=recv(fd,respuesta,sizeof respuesta-1,0);assert(n>0&&!strcmp(respuesta,"TD1 1 OK OK_PRUEBA\n"));
}
static void caducado(MonitorWifi& m,int fd){assert(!m.conexion());char c;assert(recv(fd,&c,1,0)==0);close(fd);}
int main(){
    MonitorWifi m;
    int fd=abrir(m,1000);paso(m,5999);assert(m.conexion());paso(m,6000);caducado(m,fd);
    fd=abrir(m,10000);const auto g=m.conexion();
    for(uint32_t t=10001;t<70000;t+=2000)hola(m,fd,t);
    assert(m.conexion()==g);paso(m,70000);caducado(m,fd);
    fd=abrir(m,80000);hola(m,fd,80001);
    for(uint32_t t=82001;t<160000;t+=2000)hola(m,fd,t,true);
    paso(m,160000,true);assert(m.conexion());paso(m,188001,true);caducado(m,fd);
    fd=abrir(m,0xfffffff0u);paso(m,uint32_t(0xfffffff0u+4999u));assert(m.conexion());paso(m,uint32_t(0xfffffff0u+5000u));caducado(m,fd);
    m.cerrar();std::puts("OK: TCP real loopback; 5 s sin HOLA, 60 s sin autenticar, propietario sin limite nuevo, inactividad 30 s y wrap uint32.");
}
