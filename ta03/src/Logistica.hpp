#ifndef LOGISTICA_HPP
#define LOGISTICA_HPP   

#include "Grafo.hpp"

//using namespace std;

lista* sugerir(grafo&, elem);

elem hub(grafo&);

int zonas(grafo&);

int cobertura(grafo&, elem);

lista* criticos(grafo&);

#endif