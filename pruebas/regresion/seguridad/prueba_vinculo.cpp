#include "aplicacion/VinculoWifi.h"
#include "aplicacion/CodecCanal.h"
#include <openssl/evp.h>
#include <cassert>
#include <string>
#include <cstdio>
static std::string hmac(const std::string& k,const std::string& s){unsigned n=0;uint8_t d[32];assert(HMAC(EVP_sha256(),k.data(),int(k.size()),reinterpret_cast<const unsigned char*>(s.data()),s.size(),d,&n)&&n==32);char h[65];Contrato::aHex(d,32,h);return h;}
static std::string maestro(const std::string& pin,const std::string& nonce){uint8_t d[32];const std::string sal="TD8:"+nonce;assert(PKCS5_PBKDF2_HMAC(pin.c_str(),int(pin.size()),reinterpret_cast<const unsigned char*>(sal.data()),int(sal.size()),ContratoComun::SEG_ITERACIONES,EVP_sha256(),32,d)==1);char h[65];Contrato::aHex(d,32,h);return h;}
int main(){
    VinculoWifi v;assert(v.abrir(100));for(unsigned i=0;i<1000&&!v.preparada();++i)v.paso(101+i,true,false);
    assert(v.preparada());std::string nonce=v.nonce(),pin=v.pin(),cliente="0123456789ABCDEF0123456789ABCDEF", contexto=nonce+":"+cliente;
    auto m=maestro(pin,nonce);auto prueba=hmac(m,"TD8-PAR:"+contexto);char resp[65]{};
    assert(!v.autenticar(2000,1,1,cliente.c_str(),prueba.c_str(),resp));assert(std::string(resp)==hmac(m,"TD8-OK:"+contexto));
    assert(v.propietario(1,1)&&!v.propietario(2,1));auto mac=hmac(m,"TD8-MAC:"+contexto);assert(mac==v.mac());
    v.paso(2100,true,false);assert(v.reservada());for(unsigned i=0;i<32;++i)assert(v.aes()[i]==0);assert(!v.accion()[0]);assert(!v.mac()[0]);auto recuperacion=hmac(m,"TD14-RES:"+contexto);
    std::string a=v.ofrecerReanudacion(2200,1,2),b=v.ofrecerReanudacion(2201,2,7);
    assert(a.size()==32&&b.size()==32&&a!=b);assert(a==v.ofrecerReanudacion(2202,1,2));
    const std::string nuevo=a+":"+cliente;prueba=hmac(recuperacion,"TD13-R:"+nuevo);
    assert(v.reanudar(2203,2,7,cliente.c_str(),prueba.c_str(),resp));assert(v.reanudar(2203,1,3,cliente.c_str(),prueba.c_str(),resp));
    assert(!v.reanudar(2203,1,2,cliente.c_str(),prueba.c_str(),resp));assert(v.propietario(1,2)&&!v.propietario(2,7));
    assert(std::string(resp)==hmac(recuperacion,"TD13-R-OK:"+nuevo));assert(std::string(v.mac())==hmac(recuperacion,"TD13-R-MAC:"+nuevo));assert(v.reanudar(2204,1,2,cliente.c_str(),prueba.c_str(),resp));
    v.paso(2300,true,false);assert(v.reservada());a=v.ofrecerReanudacion(2301,2,8);prueba=hmac(recuperacion,"TD13-R:"+a+":"+cliente);
    assert(v.reanudar(12301,2,8,cliente.c_str(),prueba.c_str(),resp));assert(v.reservada());
    // El primer REANUDAR pudo haberse ejecutado pero su respuesta perderse.
    a=v.ofrecerReanudacion(12302,2,9);prueba=hmac(recuperacion,"TD13-R:"+a+":"+cliente);
    assert(!v.reanudar(12303,2,9,cliente.c_str(),prueba.c_str(),resp));
    assert(v.propietario(2,9)&&!v.propietario(1,2));
    assert(std::string(resp)==hmac(recuperacion,"TD13-R-OK:"+a+":"+cliente));
    assert(std::string(v.mac())==hmac(recuperacion,"TD13-R-MAC:"+a+":"+cliente));
    v.actividadAutenticada(ContratoComun::SEG_SESION_MS-100);v.paso(ContratoComun::SEG_SESION_MS+200,true,true);assert(v.activa());
    const uint32_t corte=ContratoComun::SEG_SESION_MS+300;
    v.paso(corte,true,false);v.paso(corte+899999,true,false);assert(v.reservada());
    v.paso(corte+900000,true,false);assert(!v.reservada()&&!v.activa());assert(claves.empty());
    std::puts("OK: PBKDF2/HMAC reales OpenSSL en doble PSA, dos desafios independientes, prueba cruzada/generacion/repeticion/caducidad rechazadas y un solo propietario, recuperacion tras ACK perdido, clave estable, 15 min y actividad autenticada. AES no probado por este doble.");
}
