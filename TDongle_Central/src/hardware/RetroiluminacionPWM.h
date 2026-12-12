#pragma once
#include "Equipo.h"
// Adaptador exclusivo de GPIO38. Arduino ESP32 4.0, LEDC de 8 bits (0..256).
class RetroiluminacionPWM final {
    bool pwm_=false;
    uint8_t nivel_=0;
    uint32_t ultimoIntento_=0;
    void apagarSeguro(uint32_t ahora){
        if(pwm_)ledcDetach(Equipo::PIN_TFT_BL);
        pwm_=false;nivel_=0;ultimoIntento_=ahora;
        pinMode(Equipo::PIN_TFT_BL,OUTPUT);
        digitalWrite(Equipo::PIN_TFT_BL,Equipo::LUZ_APAGADA);
    }
    void conectar(uint32_t ahora){
        ultimoIntento_=ahora;
        pwm_=ledcAttach(Equipo::PIN_TFT_BL,5000,8);
        // No encender hasta que el controlador del panel este preparado.
        if(!pwm_||!ledcWrite(Equipo::PIN_TFT_BL,ciclo(0)))apagarSeguro(ahora);
    }
public:
    static constexpr uint32_t ciclo(uint8_t valor){return 256u-(uint32_t(valor)*256u+127u)/255u;}
    void iniciar(uint32_t ahora){apagarSeguro(ahora);conectar(ahora);}
    bool disponible()const{return pwm_;}
    uint8_t nivel()const{return nivel_;}
    void preparar(uint32_t ahora){
        if(!pwm_&&uint32_t(ahora-ultimoIntento_)>=1000u)conectar(ahora);
    }
    void aplicar(uint32_t ahora,uint8_t valor){
        if(!pwm_||valor==nivel_)return;
        if(ledcWrite(Equipo::PIN_TFT_BL,ciclo(valor)))nivel_=valor;
        else apagarSeguro(ahora);
    }
};
