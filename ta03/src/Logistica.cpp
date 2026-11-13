#include <iostream>
#include "Grafo.hpp"
#include "Logistica.hpp"

using namespace std;

//elem* sugerir(grafo&, elem);

elem hub(grafo& g){
    int max;
    elem maxNodo;
    for(elem i = 0; i<g.numeroNodos(); i++){
        if(i == 0){
            maxNodo = i;
            max = g.grado(i);
        }else{
            if(max < g.grado(i)){
                maxNodo = i;
                max = g.grado(i);
            }
        }
    }
    return maxNodo;
}

int zonas(grafo& g){
    g.desvisitarTodo();
    int zonas = 0;
    for(int i = 0; i<g.numeroNodos(); i++){
        //cout << "nodo " << i << endl;
        if(!g.estaVisitado(i)){
            //cout << "no visitado" << endl;
            zonas++;
            g.ancho(i);
        }
    }
    return zonas;
}

//int cobertura(grafo&, elem);

//elem* criticos(grafo&);