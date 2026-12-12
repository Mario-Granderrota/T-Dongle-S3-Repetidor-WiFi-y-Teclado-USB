#include <cstdio>
#include <cstdint>
#include "librerias/salvapantallas/OjoSauron.h"
#include "librerias/salvapantallas/Familia.h"
// Cada registro contiene x,y,longitud,RGB565 en little endian. Longitud 0 termina.
// El centinela 0xffff no es un color de los actores de Familia.
static bool palabra(FILE* f,unsigned v){return fputc(v&255,f)!=EOF&&fputc((v>>8)&255,f)!=EOF;}
template<class T> bool generar(const char* ruta,uint16_t base){
    FILE* f=fopen(ruta,"wb");if(!f)return false;bool ok=true;
    for(int y=0;y<60;++y){
        for(int x=0;x<160;){
            uint16_t c=T::pixel(0,x,y,base);int fin=x+1;
            while(fin<160&&T::pixel(0,fin,y,base)==c)++fin;
            if(c!=base)ok=ok&&palabra(f,x)&&palabra(f,y)&&palabra(f,fin-x)&&palabra(f,c);
            x=fin;
        }
    }
    for(int i=0;i<4;++i)ok=ok&&palabra(f,0);
    return fclose(f)==0&&ok;
}
static bool ojo(const char* ruta){
    FILE* f=fopen(ruta,"wb");if(!f)return false;bool ok=true;
    for(int y=0;y<60;++y)for(int x=0;x<160;++x)ok=ok&&palabra(f,OjoSauron::pixel(0,x,y,0));
    return fclose(f)==0&&ok;
}
int main(int argc,char** argv){return argc==3&&generar<Familia>(argv[1],0xffff)&&ojo(argv[2])?0:1;}
