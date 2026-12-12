// Generado por comun/generar_contrato.py. No editar.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define TD_VERSION "0"
namespace ContratoComun {
constexpr size_t MAX_ORDEN=1200, MAX_RESPUESTA=3200;
constexpr uint32_t SESION_MS=180000;
enum class Comando:uint8_t {INVALIDO,HOLA,ESTADO,PERFIL,POTENCIA,BRILLO,INTERNET_PROBAR,CONFIG_EDITAR,PAGINA,PANTALLA_INICIO,PANTALLA_BLOQUE,PANTALLA_FIN,VINCULAR,CANAL,ESCRIBIR_INICIO,ESCRIBIR_BLOQUE,ESCRIBIR_LISTO,ESCRIBIR_CANCELAR,LUZ,ORIENTACION,REANUDAR};
inline Comando identificar(const char* verbo,size_t n){
    if(!verbo)return Comando::INVALIDO;
    if(n==0&&!strcmp(verbo,"HOLA"))return Comando::HOLA;
    if(n==0&&!strcmp(verbo,"ESTADO"))return Comando::ESTADO;
    if(n==0&&!strcmp(verbo,"PERFIL"))return Comando::PERFIL;
    if(n==1&&!strcmp(verbo,"POTENCIA"))return Comando::POTENCIA;
    if(n==1&&!strcmp(verbo,"BRILLO"))return Comando::BRILLO;
    if(n==0&&!strcmp(verbo,"INTERNET_PROBAR"))return Comando::INTERNET_PROBAR;
    if(n==4&&!strcmp(verbo,"CONFIG_EDITAR"))return Comando::CONFIG_EDITAR;
    if(n==1&&!strcmp(verbo,"PAGINA"))return Comando::PAGINA;
    if(n==4&&!strcmp(verbo,"PANTALLA_INICIO"))return Comando::PANTALLA_INICIO;
    if(n==3&&!strcmp(verbo,"PANTALLA_BLOQUE"))return Comando::PANTALLA_BLOQUE;
    if(n==1&&!strcmp(verbo,"PANTALLA_FIN"))return Comando::PANTALLA_FIN;
    if(n==2&&!strcmp(verbo,"VINCULAR"))return Comando::VINCULAR;
    if(n==4&&!strcmp(verbo,"CANAL"))return Comando::CANAL;
    if(n==2&&!strcmp(verbo,"ESCRIBIR_INICIO"))return Comando::ESCRIBIR_INICIO;
    if(n==2&&!strcmp(verbo,"ESCRIBIR_BLOQUE"))return Comando::ESCRIBIR_BLOQUE;
    if(n==0&&!strcmp(verbo,"ESCRIBIR_LISTO"))return Comando::ESCRIBIR_LISTO;
    if(n==0&&!strcmp(verbo,"ESCRIBIR_CANCELAR"))return Comando::ESCRIBIR_CANCELAR;
    if(n==2&&!strcmp(verbo,"LUZ"))return Comando::LUZ;
    if(n==1&&!strcmp(verbo,"ORIENTACION"))return Comando::ORIENTACION;
    if(n==2&&!strcmp(verbo,"REANUDAR"))return Comando::REANUDAR;
    return Comando::INVALIDO;
}
constexpr uint16_t PUERTO_MONITOR=41731;
inline bool monitorPermitido(Comando c){return c==Comando::HOLA||c==Comando::VINCULAR||c==Comando::CANAL||c==Comando::REANUDAR;}
inline bool potenciaValida(uint32_t p){return p==28||p==34||p==44||p==56||p==72||p==80;}
constexpr const char* CAMPOS_ESTADO[]={"MS","CPU","CPU_OBJ","CPU_OK","CPU_CAMBIOS","TEMP10","TEMP_OK","ETAPA","PARADA","RADIO_OFF","WIFI","AP","NAT","CLIENTE","CLIENTE_OK","RSSI_ORIGEN","RSSI_CLIENTE","TX4","TX4_OBJ","TX4_USUARIO","TX_OK","TX_ERR","LIMITE_ENLACE","BRILLO","BRILLO_MAX","PWM_OK","IP","AP_IP","RED","AP_ESTADO","INTERNET","USB_PERFIL","USB_OK","HID_ESTADO","HID_PULSOS","BSSID_AP","BSSID_ORIGEN","HID_REMOTO","IE_OK","PAGINA","HID_PULSOS_REMOTOS","TFT_REMOTA","TFT_BYTES","MENU","VINCULO","HID_PERMITIDO","TFT_PERMITIDA","CONFIG_AP","HID_CARACTERES","CAMBIO_MS","AP_SSID","ORIGEN_SSID","LED_MODO","LED_NIVEL","LED_RGB","LED_ESTADO","HID_EMITIDOS","HID_RITMO","RADIO_CANAL","TFT_GIRO","NAT_CAMBIOS","WIFI_CORTES","WIFI_MOTIVO","MEM_LIBRE","MEM_MIN","REINICIO","BUFFERS","CONTROL_AP","MEM_BLOQUE","TCP_AP","TCP_LAN"};
constexpr uint8_t IE_PREFIJO[]={221,16,2,84,68,1,84,68,8};
constexpr size_t IE_LONGITUD=18;
constexpr unsigned TFT_ANCHO=160;
constexpr unsigned TFT_ALTO=60;
constexpr unsigned TFT_BLOQUE=192;
constexpr unsigned TFT_DURACION_MIN_MS=1000;
constexpr unsigned TFT_DURACION_MAX_MS=30000;
constexpr unsigned SEG_ITERACIONES=100000;
constexpr unsigned SEG_PIN_CARACTERES=10;
constexpr unsigned SEG_VENTANA_MS=180000;
constexpr unsigned SEG_SESION_MS=28800000;
}
