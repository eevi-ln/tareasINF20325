#include "Grafo.hpp"
#include <iostream>
using namespace std;


//using namespace std;

grafo::grafo(int n){
    Nodos = new lista[n];
    cantNodos = n;
    cantArcos = 0;
    for(int i = 0; i<n; i++){
        Nodos[i].append(i);
    }
}
grafo::~grafo(){
    delete Nodos;
}

int grafo::numeroNodos(){
    return cantNodos;
}

int grafo::numeroArcos(){
    return cantArcos;
}

void grafo::insertarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].append(b);
        Nodos[b].append(a);
        cantArcos++;
    }
}

void grafo::eliminarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].erase(b);
        Nodos[b].erase(a);
        cantArcos--;
    }
}

//int grafo::peso(elem, elem);

void grafo::print(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].print();
    }
}

bool grafo::arco(elem a, elem b){
    if(a == b){
        return false;
    }
    return Nodos[a].find(b);
}

int grafo::grado(elem a){
    if(a < 0 || a >= cantNodos){
        return -1;
    }
    return Nodos[a].size() - 1;
}

void grafo::visitar(elem a){
    Nodos[a].visitar();
}

void grafo::desvisitar(elem a){
    Nodos[a].desvisitar();
}

bool grafo::estaVisitado(elem a){
    return Nodos[a].estaVisitado();
}

void grafo::desvisitarTodo(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].desvisitar();
    }
}

//elem* grafo::profundidad(elem);


elem* grafo::ancho(elem a){
    cola q;
    elem* l = new elem[cantNodos];
    int c = 0;
    elem t;

    q.encolar(a);
    while(!q.empty()){
        l[c] = q.get();
        //cout << l[c] << ", ";
        c++;
        t = q.desencolar();
        Nodos[t].visitar();

        for(int i = 1; i<Nodos[t].size(); i++){

            if(!Nodos[Nodos[t].getValue(i)].estaVisitado()){
                q.encolar(Nodos[t].getValue(i));
                Nodos[Nodos[t].getValue(i)].visitar();
            }
        }
    }
    //cout << endl;
    return l;
}

lista* grafo::sugerirHelp(elem a){
    desvisitarTodo();
    visitar(a);

    cola q;
    for(int i = 1; i<Nodos[a].size(); i++){
        visitar(Nodos[a].getValue(i));
        q.encolar(Nodos[a].getValue(i));
    }

    lista* L = new lista;
    while(q.size()){
        elem b = q.desencolar();

        for(int i = 1; i<Nodos[b].size(); i++){
            if(!estaVisitado(Nodos[b].getValue(i))){
                L->append(Nodos[b].getValue(i));
                visitar(Nodos[b].getValue(i));
            }
        }
    }
    return L;
}

//elem* grafo::sugerir_rutas_alternativas(int id_centro);
//elem grafo::centro_mas_conectado();
//int grafo::contar_zonas_logisticas();
//int grafo::calcular_cobertura(int id_centro);
//elem* grafo::centros_criticos();