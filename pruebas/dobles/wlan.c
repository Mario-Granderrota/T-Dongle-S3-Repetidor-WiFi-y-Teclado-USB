#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
static const unsigned char guid[16]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
static const unsigned char bssid[6]={0x02,0x00,0x00,0x00,0x00,0x02};
static void dword(unsigned char* b,unsigned o,uint32_t v){memcpy(b+o,&v,4);}
static void word(unsigned char* b,unsigned o,uint16_t v){memcpy(b+o,&v,2);}
static void utf16(unsigned char* b,unsigned o,const char* s){while(*s){word(b,o,(unsigned char)*s++);o+=2;}}
uint32_t WlanOpenHandle(uint32_t v,void* x,uint32_t* version,void** handle){assert(v==2&&!x);*version=2;*handle=(void*)0x1234;return 0;}
uint32_t WlanCloseHandle(void* h,void* x){assert(h==(void*)0x1234&&!x);return 0;}
uint32_t WlanEnumInterfaces(void* h,void* x,void** p){assert(h==(void*)0x1234&&!x);unsigned char* b=calloc(1,8+532);assert(b);dword(b,0,1);memcpy(b+8,guid,16);utf16(b,24,"Wifi test");dword(b,8+528,1);*p=b;return 0;}
uint32_t WlanQueryInterface(void* h,void* g,uint32_t op,void* x,uint32_t* size,void** p,uint32_t* t){assert(h==(void*)0x1234&&!memcmp(g,guid,16)&&op==7&&!x);unsigned char* b=calloc(1,608);assert(b);dword(b,0,1);utf16(b,8,"Perfil compartido");dword(b,520,4);memcpy(b+524,"TEST",4);memcpy(b+560,"\x02\x00\x00\x00\x00\x01",6);dword(b,576,77);dword(b,580,54000);dword(b,584,54000);*size=608;*p=b;*t=0;return 0;}
void WlanFreeMemory(void* p){free(p);}
struct Param {uint32_t modo;const uint16_t* perfil;void* ssid;const unsigned char* lista;uint32_t tipo,flags;};
uint32_t WlanConnect(void* h,void* g,struct Param* p,void* x){
 assert(h==(void*)0x1234&&!memcmp(g,guid,16)&&!x);
 assert(p->modo==0&&!p->ssid&&p->tipo==1&&!p->flags);
 const char* expected="Perfil compartido";for(unsigned i=0;i<=strlen(expected);++i)assert(p->perfil[i]==(unsigned char)expected[i]);
 unsigned char l[20]={0x80,1,20,0,1,0,0,0,1,0,0,0};memcpy(l+12,bssid,6);assert(!memcmp(l,p->lista,20));
 puts("OK: WlanConnect recibido: perfil existente, GUID correcto, estructura BSSID y MAC exacta.");
 return 0;
}
