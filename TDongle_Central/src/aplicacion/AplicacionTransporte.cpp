#include "Aplicacion.h"
void Aplicacion::responder(uint32_t id,bool ok,const char* texto,bool){
    if(!monitorActual)return;
    if(cifrarRespuesta){
        char interior[1280];const int n=snprintf(interior,sizeof interior,"TD1 %lu %s %s",(unsigned long)id,ok?"OK":"ERR",texto);
        if(n<=0||size_t(n)>=sizeof interior||!codec.cifrar(vinculo,id,interior,respuestaCanal,sizeof respuestaCanal)){CriptoCanal::borrar(interior,sizeof interior);CriptoCanal::borrar(respuestaCanal,sizeof respuestaCanal);perderCanal();return;}
        monitorActual->responder(id,true,respuestaCanal);CriptoCanal::borrar(interior,sizeof interior);CriptoCanal::borrar(respuestaCanal,sizeof respuestaCanal);
    }else monitorActual->responder(id,ok,texto);
}
void Aplicacion::atenderTransporte(uint32_t ahora){
    if(!relojMonitor.vence(ahora,true))return;
    auto atender=[](void* c,Contrato::Orden& o,uint32_t t){static_cast<Aplicacion*>(c)->procesarOrden(o,t,true);};
    // El control del AP existe sin perfil, sin Internet y durante la prueba del router.
    const bool punto=!parada&&red.punto();
    const uint32_t ap=punto?uint32_t(WiFi.softAPIP()):0;
    monitorActual=&monitor;origenActual=1;
    monitor.paso(ap,ahora,this,atender,0,vinculo.propietario(1,monitor.conexion()));
    monitorActual=&monitorLan;origenActual=2;
    // Releer las interfaces despues del callback: una orden puede cambiar la red.
    const bool origen=!parada&&red.origenDisponible();
    const uint32_t mascara=origen?uint32_t(WiFi.subnetMask()):0;
    const uint32_t lan=origen&&mascara?red.ipOrigen():0;
    monitorLan.paso(lan,ahora,this,atender,mascara,vinculo.propietario(2,monitorLan.conexion()));
    monitorActual=nullptr;origenActual=0;
    const uint32_t apActual=!parada&&red.punto()?uint32_t(WiFi.softAPIP()):0;
    const uint32_t lanActual=!parada&&red.origenDisponible()&&mascara?red.ipOrigen():0;
    descubridor.paso(apActual||lanActual,apActual,lanActual,mascara);
}
void Aplicacion::iniciarTransporte(){usbOk=teclado.iniciar();}
