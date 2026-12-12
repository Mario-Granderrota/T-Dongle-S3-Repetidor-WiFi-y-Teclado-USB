#pragma once
#include <psa/crypto.h>
#include <esp_random.h>
#include <string.h>
#include <stdint.h>
namespace CriptoCanal {
inline void borrar(void* p,size_t n){volatile uint8_t* d=static_cast<volatile uint8_t*>(p);while(n--)*d++=0;}
inline void azar(uint8_t* p,size_t n){while(n){const uint32_t v=esp_random();const size_t c=n<4?n:4;memcpy(p,&v,c);p+=c;n-=c;}}
inline bool iguales(const void* a,const void* b,size_t n){const auto* x=static_cast<const uint8_t*>(a);const auto* y=static_cast<const uint8_t*>(b);uint8_t v=0;while(n--)v|=*x++^*y++;return !v;}
class Hmac final {
    psa_key_id_t clave=0;
public:
    void cerrar(){if(clave)psa_destroy_key(clave);clave=0;}
    bool iniciar(const char* texto){
        cerrar();if(!texto||psa_crypto_init()!=PSA_SUCCESS)return false;
        auto a=psa_key_attributes_init();psa_set_key_type(&a,PSA_KEY_TYPE_HMAC);psa_set_key_bits(&a,strlen(texto)*8);
        psa_set_key_usage_flags(&a,PSA_KEY_USAGE_SIGN_MESSAGE);psa_set_key_algorithm(&a,PSA_ALG_HMAC(PSA_ALG_SHA_256));
        const auto e=psa_import_key(&a,reinterpret_cast<const uint8_t*>(texto),strlen(texto),&clave);psa_reset_key_attributes(&a);return e==PSA_SUCCESS;
    }
    bool calcular(const void* texto,size_t n,uint8_t salida[32]){
        size_t l=0;return clave&&psa_mac_compute(clave,PSA_ALG_HMAC(PSA_ALG_SHA_256),static_cast<const uint8_t*>(texto),n,salida,32,&l)==PSA_SUCCESS&&l==32;
    }
    Hmac()=default;Hmac(const Hmac&)=delete;Hmac& operator=(const Hmac&)=delete;
    ~Hmac(){cerrar();}
};
inline bool hmac(const char* clave,const char* texto,uint8_t salida[32]){Hmac h;return h.iniciar(clave)&&h.calcular(texto,strlen(texto),salida);}
inline bool aes(bool cifrar,const uint8_t clave[32],const uint8_t iv[16],const uint8_t* datos,size_t n,uint8_t* salida,size_t capacidad){
    if(!n||n%16||capacidad<n+16||psa_crypto_init()!=PSA_SUCCESS)return false;
    auto a=psa_key_attributes_init();psa_set_key_type(&a,PSA_KEY_TYPE_AES);psa_set_key_bits(&a,256);
    psa_set_key_usage_flags(&a,cifrar?PSA_KEY_USAGE_ENCRYPT:PSA_KEY_USAGE_DECRYPT);psa_set_key_algorithm(&a,PSA_ALG_CBC_NO_PADDING);
    psa_key_id_t id=0;const auto e=psa_import_key(&a,clave,32,&id);psa_reset_key_attributes(&a);if(e!=PSA_SUCCESS)return false;
    auto op=psa_cipher_operation_init();size_t usados=0,fin=0;
    bool bien=(cifrar?psa_cipher_encrypt_setup(&op,id,PSA_ALG_CBC_NO_PADDING):psa_cipher_decrypt_setup(&op,id,PSA_ALG_CBC_NO_PADDING))==PSA_SUCCESS;
    bien=bien&&psa_cipher_set_iv(&op,iv,16)==PSA_SUCCESS;
    bien=bien&&psa_cipher_update(&op,datos,n,salida,capacidad,&usados)==PSA_SUCCESS;
    bien=bien&&psa_cipher_finish(&op,salida+usados,capacidad-usados,&fin)==PSA_SUCCESS&&usados+fin==n;
    psa_cipher_abort(&op);psa_destroy_key(id);return bien;
}
}
