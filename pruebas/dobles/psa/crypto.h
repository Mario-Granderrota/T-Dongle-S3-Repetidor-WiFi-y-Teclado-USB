#pragma once
// Doble de host: HMAC real OpenSSL; AES deliberadamente NO implementado.
#include <openssl/hmac.h>
#include <vector>
#include <map>
#include <cstdint>
#include <cstddef>
using psa_key_id_t=uint32_t;
using psa_status_t=int;
constexpr int PSA_SUCCESS=0, PSA_KEY_TYPE_HMAC=1, PSA_KEY_TYPE_AES=2, PSA_KEY_USAGE_SIGN_MESSAGE=1, PSA_KEY_USAGE_ENCRYPT=2, PSA_KEY_USAGE_DECRYPT=4, PSA_ALG_SHA_256=1, PSA_ALG_CBC_NO_PADDING=2;
constexpr int PSA_ALG_HMAC(int x){return x+100;}
struct psa_key_attributes_t{};
struct psa_cipher_operation_t{};
inline auto psa_key_attributes_init(){return psa_key_attributes_t{};}
inline auto psa_cipher_operation_init(){return psa_cipher_operation_t{};}
inline int psa_crypto_init(){return PSA_SUCCESS;}
inline void psa_set_key_type(psa_key_attributes_t*,int){}
inline void psa_set_key_bits(psa_key_attributes_t*,size_t){}
inline void psa_set_key_usage_flags(psa_key_attributes_t*,int){}
inline void psa_set_key_algorithm(psa_key_attributes_t*,int){}
inline void psa_reset_key_attributes(psa_key_attributes_t*){}
inline std::map<psa_key_id_t,std::vector<uint8_t>> claves;
inline psa_key_id_t siguiente=0;
inline int psa_import_key(const psa_key_attributes_t*,const uint8_t* d,size_t n,psa_key_id_t* id){*id=++siguiente;claves[*id]={d,d+n};return 0;}
inline int psa_destroy_key(psa_key_id_t id){claves.erase(id);return 0;}
inline int psa_mac_compute(psa_key_id_t id,int,const uint8_t* d,size_t n,uint8_t* out,size_t cap,size_t* l){auto it=claves.find(id);if(it==claves.end()||cap<32)return -1;unsigned longitud=0;if(!HMAC(EVP_sha256(),it->second.data(),int(it->second.size()),d,n,out,&longitud))return -1;*l=longitud;return 0;}
inline int psa_cipher_encrypt_setup(psa_cipher_operation_t*,psa_key_id_t,int){return -1;}
inline int psa_cipher_decrypt_setup(psa_cipher_operation_t*,psa_key_id_t,int){return -1;}
inline int psa_cipher_set_iv(psa_cipher_operation_t*,const uint8_t*,size_t){return -1;}
inline int psa_cipher_update(psa_cipher_operation_t*,const uint8_t*,size_t,uint8_t*,size_t,size_t*){return -1;}
inline int psa_cipher_finish(psa_cipher_operation_t*,uint8_t*,size_t,size_t*){return -1;}
inline int psa_cipher_abort(psa_cipher_operation_t*){return 0;}

#define PSA_KEY_ATTRIBUTES_INIT {}
constexpr int PSA_KEY_USAGE_VERIFY_MESSAGE=8;
inline int psa_mac_verify(psa_key_id_t id,int alg,const uint8_t* d,size_t n,const uint8_t* firma,size_t nf){uint8_t calculada[32];size_t l=0;if(nf!=32||psa_mac_compute(id,alg,d,n,calculada,sizeof calculada,&l)||l!=nf)return -1;return CRYPTO_memcmp(calculada,firma,32)?-1:0;}
