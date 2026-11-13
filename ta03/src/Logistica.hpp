#ifndef LOGISTICA_HPP
#define LOGISTICA_HPP   

#include "Grafo.hpp"

//using namespace std;

elem* sugerir(grafo&, elem);

elem hub(grafo&);

int zonas(grafo&);

int cobertura(grafo&, elem);

elem* criticos(grafo&);

#endif