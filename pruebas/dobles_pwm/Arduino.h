#pragma once
#include <cstdint>
#include <cstddef>
constexpr uint8_t LOW=0,HIGH=1,OUTPUT=2;
inline bool falloAttach=false,falloWrite=false,conectado=false;
inline unsigned attaches=0,writes=0,detaches=0,cicloReal=0,gpio=HIGH;
inline void pinMode(uint8_t pin,int modo){(void)pin;(void)modo;}
inline void digitalWrite(uint8_t pin,uint8_t valor){(void)pin;gpio=valor;}
inline bool ledcAttach(uint8_t pin,uint32_t frec,uint8_t bits){(void)pin;(void)frec;(void)bits;++attaches;return conectado=!falloAttach;}
inline bool ledcWrite(uint8_t pin,uint32_t duty){(void)pin;++writes;if(!conectado||falloWrite)return false;cicloReal=duty;return true;}
inline bool ledcDetach(uint8_t pin){(void)pin;++detaches;conectado=false;return true;}
