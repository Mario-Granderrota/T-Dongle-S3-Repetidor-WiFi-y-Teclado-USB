#include <cassert>
#include <cstdio>
#include <cstring>
#include <arpa/inet.h>
#include "hardware/DescubridorUDP.h"
int main(){
    DescubridorUDP d;
    int fd=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);assert(fd>=0);
    sockaddr_in local{};local.sin_family=AF_INET;local.sin_addr.s_addr=inet_addr("127.0.0.2");assert(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)==0);
    timeval timeout{1,0};assert(setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout)==0);
    sockaddr_in destino{};destino.sin_family=AF_INET;destino.sin_port=htons(41730);destino.sin_addr.s_addr=inet_addr("127.0.0.1");
    d.paso(true,0,inet_addr("127.0.0.1"),inet_addr("255.255.255.0"));
    const char* m="TD8 BUSCAR 0123456789ABCDEF0123456789ABCDEF";
    assert(sendto(fd,m,strlen(m),0,reinterpret_cast<sockaddr*>(&destino),sizeof destino)==43);
    d.paso(true,0,inet_addr("127.0.0.1"),inet_addr("255.255.255.0"));
    char respuesta[200]{};assert(recv(fd,respuesta,sizeof respuesta-1,0)>0);assert(strstr(respuesta,"FW=0 IP=127.0.0.1 TCP=41731"));
    d.paso(false,0,0,0);close(fd);std::puts("OK: descubrimiento UDP real con LAN activa y AP ausente.");
}
