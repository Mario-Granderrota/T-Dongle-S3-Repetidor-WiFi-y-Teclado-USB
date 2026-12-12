#pragma once
#include "MapaES.h"
#include "Contrato.h"
// Fragmento de documento validado: texto, LF y Tab, sin Ctrl, GUI ni informes crudos.
// La vista previa ASCII representa los caracteres no ASCII por su codigo Unicode.
class TextoRemoto final {
    PulsacionPrueba pulsos_[128]{};
    char vista_[385]{};
    size_t cantidad_=0;unsigned caracteres_=0;
public:
    static constexpr unsigned MAX_CARACTERES=64;
    void limpiar(){memset(pulsos_,0,sizeof pulsos_);memset(vista_,0,sizeof vista_);cantidad_=0;caracteres_=0;}
    bool preparar(const char* hex){
        limpiar();uint8_t bytes[192];size_t n=0;
        if(!Contrato::hex(hex,bytes,sizeof bytes,n))return false;
        unsigned caracteres=0;size_t v=0;
        for(size_t i=0;i<n;){
            uint16_t c=bytes[i++];
            if(c>=0xC2&&c<=0xDF){if(i>=n||(bytes[i]&0xC0)!=0x80){limpiar();return false;}c=uint16_t((c&31)<<6)|(bytes[i++]&63);}
            else if(c==0xE2){if(i+1>=n||bytes[i]!=0x82||bytes[i+1]!=0xAC){limpiar();return false;}c=0x20AC;i+=2;}
            else if(c>=128){limpiar();return false;}
            if(++caracteres>MAX_CARACTERES){limpiar();return false;}
            const CaracterES* encontrado=nullptr;
            for(const auto& item:MAPA_ES)if(item.codigo==c){encontrado=&item;break;}
            if(!encontrado){limpiar();return false;}
            for(unsigned k=0;k<encontrado->cantidad;++k)pulsos_[cantidad_++]=encontrado->pulsos[k];
            if(c>=32&&c<128)vista_[v++]=char(c);else{snprintf(vista_+v,sizeof vista_-v,"\\u%04X",unsigned(c));v+=6;}
        }
        caracteres_=caracteres;return cantidad_!=0;
    }
    const PulsacionPrueba* pulsos()const{return pulsos_;}
    size_t cantidad()const{return cantidad_;}
    unsigned caracteres()const{return caracteres_;}
    void fila(unsigned n,char* out)const{const size_t inicio=n*26u,l=strlen(vista_);size_t c=inicio<l?l-inicio:0;if(c>26)c=26;if(c)memcpy(out,vista_+inicio,c);out[c]=0;}
};
