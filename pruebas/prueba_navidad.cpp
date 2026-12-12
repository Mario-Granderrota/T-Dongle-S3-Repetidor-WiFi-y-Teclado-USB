#include <cstdio>
#include <cassert>
#include <string>
#include "aplicacion/PantallaRemota.h"
static std::string firma(const char* clave,const char* verbo,const std::string& args){
    std::string s=std::string("TD1-TFT:")+verbo+":"+args;unsigned n=0;uint8_t d[32];char hex[65];
    assert(HMAC(EVP_sha256(),clave,32,reinterpret_cast<const unsigned char*>(s.data()),s.size(),d,&n)&&n==32);Contrato::aHex(d,32,hex);return hex;
}
static void cargar(PantallaRemota& p,const char* tipo,const char* duracion,uint32_t ahora){
    const char* clave="0123456789ABCDEF0123456789ABCDEF";
    assert(p.habilitarSesion(ahora,clave));std::string args=std::string(tipo)+" "+duracion+" 19200";
    assert(!p.iniciar(ahora,tipo,duracion,"19200",firma(clave,"INICIO",args).c_str()));
    const std::string bloque(TransferenciaPantalla::BLOQUE*2,'0');
    for(unsigned i=0;i<19200;i+=TransferenciaPantalla::BLOQUE){auto pos=std::to_string(i);assert(!p.bloque(ahora,pos.c_str(),bloque.c_str(),firma(clave,"BLOQUE",pos+" "+bloque).c_str()));}
    assert(!p.terminar(ahora,firma(clave,"FIN","").c_str()));assert(p.visible());
}
int main(){
    PantallaRemota p; cargar(p,"A","0",1000);assert(p.salvapantallas()&&p.arbol());unsigned filas=0,puntos=0;
    auto fila=[&](unsigned y,uint16_t*){assert(y==filas++);};auto punto=[&](unsigned x,unsigned y,uint16_t* datos){assert(x+3<=160&&y+3<=60);for(unsigned i=0;i<9;++i)assert(datos[i]==datos[0]);++puntos;};
    p.presentar(fila);assert(filas==4);p.animar(1200,punto);assert(puntos==0);
    for(unsigned i=0;i<14;++i){p.presentar(fila);}assert(filas==60);p.animar(1200,punto);assert(puntos==6);
    p.animar(1250,punto);assert(puntos==6);auto color=p.colorMedio();p.animar(1400,punto);assert(puntos==12&&color!=p.colorMedio());
    p.paso(100000,true,false,false);assert(p.visible());p.paso(100001,true,true,false);assert(!p.visible());
    cargar(p,"I","0",200000);p.paso(201000,true,false,false);assert(p.visible()&&!p.arbol());p.paso(201001,false,false,false);assert(!p.visible());
    cargar(p,"T","1000",300000);p.paso(300500,true,false,true);assert(p.visible());p.paso(301000,true,false,true);assert(!p.visible());
    cargar(p,"I","1000",400000);p.paso(400001,true,false,false);assert(!p.visible());
    const char* clave="0123456789ABCDEF0123456789ABCDEF";assert(p.habilitarSesion(500000,clave));
    assert(p.iniciar(500000,"T","0","19200",firma(clave,"INICIO","T 0 19200").c_str()));p.cancelar();
    assert(p.habilitarSesion(500000,clave));assert(p.iniciar(500000,"A","0","19200","BAD"));p.cancelar();
    // Belen: mismo transporte autenticado, sin heap de imagen adicional.
    cargar(p,"B","0",600000);assert(p.belen()&&!p.arbol()&&p.salvapantallas()&&p.escenaBelen()==0);
    unsigned filasB=0,parches=0,filasAnim=0;uint16_t matriz[60][160]{};
    p.animarBelen(600000,[&](unsigned,unsigned,unsigned,unsigned,uint16_t*){assert(false);});
    for(unsigned k=0;k<15;++k)p.presentar([&](unsigned y,uint16_t* v){assert(y==filasB++);memcpy(matriz[y],v,320);});
    assert(filasB==60);
    auto region=[&](unsigned x,unsigned y,unsigned w,unsigned h,uint16_t* v){
        assert(x+w<=160&&y+h<=60);assert((x==74&&y==7&&w==3&&h==3)||(x==80&&y>=26&&y<53&&w==80&&h==1));
        ++parches;if(h==1)++filasAnim;
        for(unsigned j=0;j<h;++j)for(unsigned i=0;i<w;++i)matriz[y+j][x+i]=v[j*w+i];
    };
    for(unsigned k=0;k<28;++k){const auto antes=parches;p.animarBelen(600000,region);assert(parches==antes+1);}
    assert(parches==28&&filasAnim==27&&matriz[32][134]!=0);
    p.animarBelen(600100,region);assert(parches==28);
    uint32_t colorB=p.colorMedio();
    for(unsigned fase=1;fase<=15;++fase){for(unsigned k=0;k<28;++k)p.animarBelen(600000+fase*1200,region);}
    assert(parches==16*28&&matriz[32][134]==0); // se restaura el sitio inicial
    assert(matriz[35][86]!=0&&matriz[36][101]!=0&&matriz[35][116]!=0); // tres Reyes arrodillados
    assert(p.colorMedio()!=colorB&&p.escenaBelen()==2);
    p.repintar();unsigned a=parches;p.animarBelen(620000,region);assert(parches==a);
    p.paso(630000,true,false,false);assert(p.belen());p.paso(630001,true,true,false);assert(!p.visible());
    cargar(p,"B","0",640000);p.paso(640001,false,false,true);assert(!p.visible());
    std::puts("OK: Belen firmado, 60 filas de fondo, un parche por paso, 3 Reyes en movimiento y adoracion, fondo restaurado, LED, repintado, corte/BOOT/termica.");
    std::puts("OK: saver I/A persists during cut, BOOT/thermal stop, timed T/I, signed transfer, 4 rows/step and 6 3x3 regions/350 ms.");
}
