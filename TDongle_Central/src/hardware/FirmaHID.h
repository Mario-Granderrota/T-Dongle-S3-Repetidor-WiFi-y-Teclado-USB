#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <esp_random.h>
#include <psa/crypto.h>
// Clave de 128 bits codificada como 32 caracteres hex ASCII. Nunca va por TCP.
// PSA se ocupa de la primitiva criptografica; la clave solo vive en RAM.
namespace FirmaHID {
inline void borrar(void* p,size_t n){volatile uint8_t* d=static_cast<volatile uint8_t*>(p);while(n--)*d++=0;}
inline bool verificar(const char* clave,const char* texto,const uint8_t firma[32]){
    if(psa_crypto_init()!=PSA_SUCCESS)return false;
    psa_key_attributes_t a=PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&a,PSA_KEY_TYPE_HMAC);psa_set_key_bits(&a,256);
    psa_set_key_usage_flags(&a,PSA_KEY_USAGE_VERIFY_MESSAGE);
    psa_set_key_algorithm(&a,PSA_ALG_HMAC(PSA_ALG_SHA_256));
    psa_key_id_t id=0;
    const auto importado=psa_import_key(&a,reinterpret_cast<const uint8_t*>(clave),32,&id);
    psa_reset_key_attributes(&a);
    if(importado!=PSA_SUCCESS)return false;
    const auto resultado=psa_mac_verify(id,PSA_ALG_HMAC(PSA_ALG_SHA_256),reinterpret_cast<const uint8_t*>(texto),strlen(texto),firma,32);
    psa_destroy_key(id);return resultado==PSA_SUCCESS;
}
}
