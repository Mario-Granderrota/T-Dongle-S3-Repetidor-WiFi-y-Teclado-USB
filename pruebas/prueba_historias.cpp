#include <cassert>
#include <cstdio>
#include <array>
#include <fstream>
#include <string>
#include <algorithm>
#include "aplicacion/PantallaRemota.h"
using Imagen=std::array<uint16_t,9600>;
using Fondo=std::array<uint8_t,19200>;
static constexpr const char* clave="0123456789ABCDEF0123456789ABCDEF";
static std::string firma(const char* verbo,const std::string& args){
    const std::string s=std::string("TD1-TFT:")+verbo+":"+args;unsigned n=0;uint8_t d[32];char hex[65];
    assert(HMAC(EVP_sha256(),clave,32,reinterpret_cast<const unsigned char*>(s.data()),s.size(),d,&n)&&n==32);
    Contrato::aHex(d,32,hex);return hex;
}
static Fondo leer(const std::string& ruta){
    Fondo datos{};std::ifstream f(ruta,std::ios::binary);assert(f.read(reinterpret_cast<char*>(datos.data()),datos.size()));assert(f.peek()==EOF);return datos;
}
static void cargar(PantallaRemota& p,char tipo,const Fondo& datos,uint32_t ahora,const char* duracion="0"){
    const std::string t(1,tipo),args=t+" "+duracion+" 19200";
    assert(p.habilitarSesion(ahora,clave));
    assert(!p.iniciar(ahora,t.c_str(),duracion,"19200",firma("INICIO",args).c_str()));
    for(unsigned i=0;i<datos.size();i+=TransferenciaPantalla::BLOQUE){
        char hex[TransferenciaPantalla::BLOQUE*2+1];Contrato::aHex(datos.data()+i,TransferenciaPantalla::BLOQUE,hex);
        const auto pos=std::to_string(i);
        assert(!p.bloque(ahora,pos.c_str(),hex,firma("BLOQUE",pos+" "+hex).c_str()));
    }
    assert(!p.terminar(ahora,firma("FIN","").c_str()));assert(p.visible());
}
static void presentar(PantallaRemota& p,Imagen& imagen){
    unsigned filas=0;
    for(unsigned k=0;k<15;++k){
        const auto antes=filas;
        p.presentar([&](unsigned y,uint16_t* v){assert(y==filas++);std::copy_n(v,160,imagen.data()+y*160);});
        assert(filas-antes==4);
    }
    assert(filas==60);
}
struct Medida {unsigned parches=0,pixeles=0;};
static Medida animar(PantallaRemota& p,Imagen& imagen,uint32_t ahora){
    Medida m;
    for(unsigned k=0;k<60;++k){
        const auto antes=m.parches;
        p.animarHistoria(ahora,[&](unsigned x,unsigned y,unsigned w,unsigned h,uint16_t* v){
            assert(h==1&&w&&x+w<=160&&y<60&&v);++m.parches;m.pixeles+=w;
            std::copy_n(v,w,imagen.data()+y*160+x);
        });
        assert(m.parches-antes<=1);
    }
    return m;
}
static void guardar(const std::string& ruta,const Imagen& img){
    std::ofstream out(ruta,std::ios::binary);assert(out);out<<"P6\n160 60\n255\n";
    for(uint16_t c:img){const unsigned char v[]={static_cast<unsigned char>(((c>>11)&31)*255/31),static_cast<unsigned char>(((c>>5)&63)*255/63),static_cast<unsigned char>((c&31)*255/31)};out.write(reinterpret_cast<const char*>(v),3);}
    assert(out);
}
int main(int argc,char** argv){
    assert(argc==3);const std::string ruta=argv[1],salida=argv[2];
    struct Caso {char tipo;unsigned periodo,fases,intermedia;};
    const Caso casos[]={{'C',220,16,5},{'K',650,18,6},{'P',240,16,6},{ 'F',300,48,18},{'J',420,24,10},{'M',500,26,14},{ 'O',250,32,10}};
    for(const auto& caso:casos){
        const std::string tipo(1,caso.tipo);const auto datos=leer(ruta+"/"+tipo+".rgb565");
        PantallaRemota p;Imagen imagen{};uint32_t ahora=UINT32_MAX-500;
        cargar(p,caso.tipo,datos,ahora);assert(p.historia()&&!p.arbol()&&!p.belen()&&p.salvapantallas());
        // Ningun parche antes de que el fondo este presentado.
        assert(animar(p,imagen,ahora).parches==0);
        presentar(p,imagen);const auto fondo=imagen;
        unsigned cambios=0,pixeles=0,maximo=0;uint32_t ambiente0=p.colorMedio();bool ambienteCambio=false;
        Imagen inicial{};
        for(unsigned fase=0;fase<=caso.fases;++fase){
            if(fase)ahora+=caso.periodo;
            const auto previa=imagen;const Medida m=animar(p,imagen,ahora);
            if(imagen!=previa)++cambios;
            assert(m.pixeles<9600);pixeles+=m.pixeles;maximo=std::max(maximo,m.pixeles);
            if(p.colorMedio()!=ambiente0)ambienteCambio=true;
            assert(p.rotuloHistoria()&&*p.rotuloHistoria());
            if(fase==0)inicial=imagen;
            if(fase==caso.fases)assert(imagen==inicial); // ciclo cerrado
            // Comparar salida incremental con una restauracion completa del fondo.
            PantallaRemota copia=p;Imagen referencia{};copia.repintar();presentar(copia,referencia);
            animar(copia,referencia,ahora);assert(referencia==imagen);
            assert(animar(p,imagen,ahora).parches==0); // sin actividad entre fases
            if(((caso.tipo=='O'||caso.tipo=='F')&&fase<caso.fases)||fase==0||fase==caso.intermedia||fase==caso.fases-2){
                guardar(salida+"/"+tipo+"_"+std::to_string(fase)+".ppm",imagen);
            }
        }
        assert(cambios>=3&&ambienteCambio&&(caso.tipo=='O'||imagen!=fondo));
        p.paso(ahora+1,true,false,false);assert(p.visible()); // corte TCP
        p.paso(ahora+2,true,true,false);assert(!p.visible()); // BOOT
        cargar(p,caso.tipo,datos,ahora);p.paso(ahora+1,false,false,true);assert(!p.visible()); // termica/permiso
        cargar(p,caso.tipo,datos,ahora,"1000");p.paso(ahora+999,true,false,true);assert(p.visible());p.paso(ahora+1000,true,false,true);assert(!p.visible());
        std::printf("OK %c: %u fases + cierre, %u cambios, max %u pixeles/fase, media %.1f (RGB565), delta=repintado, rollover/BOOT/termica/LED.\n",caso.tipo,caso.fases,cambios,maximo,double(pixeles)/(caso.fases+1));
    }
    PantallaRemota p;assert(p.habilitarSesion(0,clave));
    for(const char* t:{"","CK","c","X"}){const std::string args=std::string(t)+" 0 19200";assert(p.iniciar(0,t,"0","19200",firma("INICIO",args).c_str()));}
    assert(p.iniciar(0,"C","0","19200","INVALIDA"));
    std::printf("OK tipos invalidos y firma invalida; instancia animacion=%zu bytes; fila de trabajo=320 bytes.\n",sizeof(HistoriasAnimadas));
}
