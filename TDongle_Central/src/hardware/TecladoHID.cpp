#include "TecladoHID.h"
#include <USB.h>
#include <USBHIDKeyboard.h>
#include <tusb.h>

bool TecladoHID::iniciar(){
    // La construccion registra HID en TinyUSB. No instanciar si se eligio CDC.
    static USBHIDKeyboard teclado;
    USB.productName("T-Dongle - teclado HID");
    USB.webUSB(false);
    teclado.begin(KeyboardLayout_es_ES);
    iniciado_=USB.begin();
    return iniciado_;
}
bool TecladoHID::disponible() const {
    return iniciado_&&tud_mounted()&&!tud_suspended()&&tud_hid_get_protocol()==HID_PROTOCOL_REPORT;
}
bool TecladoHID::listo() const {return disponible()&&tud_hid_ready();}
bool TecladoHID::enviar(uint8_t modificador,uint8_t tecla){
    if(!listo())return false;
    const uint8_t teclas[6]={tecla,0,0,0,0,0};
    return tud_hid_keyboard_report(HID_REPORT_ID_KEYBOARD,modificador,teclas);
}
