#ifndef LOGISTICA_HPP
#define LOGISTICA_HPP   

#include "Digrafo.hpp"
#include "Grafo.hpp"

//using namespace std;

lista* sugerir(grafo&, elem);

elem hub(grafo&);

int zonas(grafo&);

int cobertura(grafo&, elem);

lista* criticos(grafo&);

lista* ruta(digrafo&, elem, elem, int*); // falta implementar

lista* congestion(digrafo&);

#endif
