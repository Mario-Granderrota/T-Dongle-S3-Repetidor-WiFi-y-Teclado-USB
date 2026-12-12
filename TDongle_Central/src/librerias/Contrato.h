#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "ContratoGenerado.h"
namespace Contrato {
constexpr size_t MAX_LINEA=ContratoComun::MAX_ORDEN, MAX_ARGUMENTOS=8;
constexpr uint32_t SESION_MS=ContratoComun::SESION_MS;
inline bool entero(const char* s,uint32_t& v,uint32_t max=UINT32_MAX){
    if(!s||!*s)return false;
    v=0; for(;*s;++s){if(*s<'0'||*s>'9')return false; uint32_t d=*s-'0'; if(d>max||v>(max-d)/10)return false;v=v*10+d;}return true;
}
inline int digito(char c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;}
inline bool hex(const char* s,uint8_t* d,size_t cap,size_t& n){n=0;if(!s)return false;size_t l=strlen(s);if(!l||l%2||l/2>cap)return false;for(size_t i=0;i<l;i+=2){int a=digito(s[i]),b=digito(s[i+1]);if(a<0||b<0)return false;d[n++]=uint8_t(a*16+b);}return true;}
inline void aHex(const uint8_t* d,size_t n,char* s){static const char t[]="0123456789ABCDEF";for(size_t i=0;i<n;++i){s[i*2]=t[d[i]>>4];s[i*2+1]=t[d[i]&15];}s[n*2]=0;}
inline bool campo(const char* s,char* d,size_t cap){size_t n=0;if(!cap||!hex(s,(uint8_t*)d,cap-1,n)||memchr(d,0,n))return false;d[n]=0;return true;}
struct Orden {uint32_t id=0;char* verbo=nullptr;char* args[MAX_ARGUMENTOS]{};size_t n=0;};
inline bool analizar(char* linea,Orden& o){o={};char* partes[MAX_ARGUMENTOS+3]{};size_t n=0;char* p=linea;
    if(!p||!*p)return false;
    while(*p){if(*p==' '){++p;continue;}if(n==MAX_ARGUMENTOS+3)return false;partes[n++]=p;while(*p&&*p!=' ')++p;if(*p)*p++=0;}
    if(n<3||strcmp(partes[0],"TD1")||!entero(partes[1],o.id)||!o.id)return false;
    o.verbo=partes[2];o.n=n-3;for(size_t i=0;i<o.n;++i)o.args[i]=partes[i+3];return true;}
class Linea {
    char datos[MAX_LINEA+1]{};size_t usados=0;bool descartar=false;
public:
    void limpiar(){memset(datos,0,usados+1);usados=0;descartar=false;}
    // Tras trama malformada no reinterpretar su sufijo como una orden.
    int recibir(uint8_t c){if(c=='\n'){if(descartar){limpiar();return -1;}datos[usados]=0;return usados?1:0;}
        if(descartar)return 0;
        if(c<32||c>126||usados==MAX_LINEA){descartar=true;return 0;}
        datos[usados++]=char(c);return 0;}
    char* texto(){return datos;}
};
class Sesion {
    bool activa=false;uint32_t ultima=0;
public:
    void cerrar(){activa=false;}
    void abrir(uint32_t ahora){activa=true;ultima=ahora;}
    bool vigente(uint32_t ahora)const{return activa&&uint32_t(ahora-ultima)<SESION_MS;}
    bool tocar(uint32_t ahora){if(!vigente(ahora)){cerrar();return false;}ultima=ahora;return true;}
};
}
