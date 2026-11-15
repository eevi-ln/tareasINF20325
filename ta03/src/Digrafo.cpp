#include "Digrafo.hpp"
#include <iostream>
using namespace std;

digrafo::digrafo(int n){
    Nodos = new lista[n];
    cantNodos = n;
    cantArcos = 0;
    for(int i = 0; i<n; i   ++){
        Nodos[i].append(i);
    }
}
digrafo::~digrafo(){
    delete Nodos;
}

int digrafo::numeroNodos(){
    return cantNodos;
}

int digrafo::numeroArcos(){
    return cantArcos;
}

void digrafo::insertarArco(elem a, elem b, int p){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].append(b,p);
        cantArcos++;
    }
}

void digrafo::eliminarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].erase(b);
        cantArcos--;
    }
}

int digrafo::peso(elem a, elem b){
    return Nodos[a].getPeso(b);
}

void digrafo::print(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].printDigrafo();
    }
}

bool digrafo::arco(elem a, elem b){
    if(a == b || a < 0 || b < 0 || a >= cantNodos || b >= cantNodos){
        return false;
    }
    return Nodos[a].find(b);
}

int digrafo::grado(elem a){
    if(a < 0 || a >= cantNodos){
        return -1;
    }
    return Nodos[a].size() - 1;
}

void digrafo::visitar(elem a){
    Nodos[a].visitar();
}

void digrafo::desvisitar(elem a){
    Nodos[a].desvisitar();
}

bool digrafo::estaVisitado(elem a){
    return Nodos[a].estaVisitado();
}

void digrafo::desvisitarTodo(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].desvisitar();
    }
}

//elem* digrafo::profundidad(elem);


elem* digrafo::ancho(elem a){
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

lista* digrafo::conexiones(elem a){
    return &(Nodos[a]);
}