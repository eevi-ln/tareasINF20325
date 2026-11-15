#include <iostream>
#include "Digrafo.hpp"
#include "Grafo.hpp"
#include "Logistica.hpp"

using namespace std;

lista* sugerir(grafo& g, elem a){
    return g.sugerirHelp(a);
}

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

int cobertura(grafo& g, elem a){
    lista* L = sugerir(g,a);
    
    return L->size() + g.grado(a);
}


lista* criticos(grafo& g){
    g.desvisitarTodo();
    int zonasActual = zonas(g);
    lista* L = new lista;
    g.desvisitarTodo();

    for(int i = 0; i<g.numeroNodos(); i++){
        g.visitar(i);
        if(zonas(g) > zonasActual){
            L->append(i);
        }
        g.desvisitarTodo();
    }
    return L;

}

lista* ruta(digrafo& /*g*/, elem /*origen*/, elem /*destino*/, int* /*costo*/) //falta implementar
{
	std::cout << "xd";
	lista* temp = new lista;
	return temp;
}

lista* congestion(digrafo& g){
    int* a = new int[g.numeroNodos()];

    for(int i = 0; i<g.numeroNodos(); i++){
        a[i] = 0;
    }

    

    for(int i = 0; i<g.numeroNodos(); i++){
        for(int j = 1; j<(g.conexiones(i))->size(); j++){
            //(g.conexiones(i))->printDigrafo();

            //cout << "peso a sumar: " << (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j)) << endl;


            a[i] += (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j));
            a[(g.conexiones(i))->getValue(j)] -= (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j));

            /*
            for(int i = 0; i<g.numeroNodos(); i++){
                cout << a[i] << " ";
            }
            cout << endl;
            */
        }
    }

    lista* L = new lista;
    for(int i = 0; i<g.numeroNodos(); i++){
        if(a[i] < 0){
            L->append(i);
        }
    }

    delete[] a;
    return L;
}
