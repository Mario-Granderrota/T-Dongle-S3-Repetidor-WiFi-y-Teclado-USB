// Raiz de composicion EOO: una instancia fija para el unico hardware fisico.
#include "../aplicacion/Aplicacion.h"
#include "Arranque.h"
namespace { Aplicacion aplicacion; }
void iniciarRepetidor(){aplicacion.iniciar();}
void pasoRepetidor(){aplicacion.paso();}
