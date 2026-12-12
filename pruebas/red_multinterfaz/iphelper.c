#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>
#include <stddef.h>
typedef struct { uint32_t ip,index,mask,bc,reasm; uint16_t unused,type; } iprow;
typedef struct { uint32_t count; iprow rows[8]; } iptable;
typedef struct { uint16_t name[256]; uint32_t index,type,mtu,speed,maclen; uint8_t mac[8]; uint32_t admin,oper,counters[14]; uint8_t desc[256]; } ifrow;
_Static_assert(sizeof(iprow)==24,"IP row ABI");
_Static_assert(sizeof(ifrow)==860 && offsetof(ifrow,oper)==544,"IF row ABI");
uint32_t GetIpAddrTable(iptable *p,uint32_t *sz,int sorted){ (void)sorted; if(!p||*sz<sizeof(iptable)){*sz=sizeof(iptable);return 122;} memset(p,0,sizeof(*p));p->count=8;
const char *ips[]={"192.168.50.132","10.77.0.10","192.168.73.2","192.168.50.134","10.5.0.2","172.16.0.2","192.168.9.9","192.168.2.2"};
const char *masks[]={"255.255.255.0","255.255.255.255","255.255.255.0","255.255.255.0","255.255.255.0","255.255.0.0","255.255.255.254","255.255.255.0"};
for(unsigned i=0;i<8;i++){p->rows[i].ip=inet_addr(ips[i]);p->rows[i].mask=inet_addr(masks[i]);p->rows[i].index=i+1;}return 0;}
uint32_t GetIfEntry(ifrow *p){unsigned i=p->index; p->type=(i==2||i==5)?131:71;p->oper=i==8?2:5;return 0;}
