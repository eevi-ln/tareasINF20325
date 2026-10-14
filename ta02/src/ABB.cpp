#include "ABB.hpp"
#include <iostream>

using namespace std;

tABB::tABB(){
    raiz = nullptr;
    numNodos = 0;
}

tABB::~tABB(){
    clear();
}

bool tABB::insertar(const Enemigo &dato){
    int id = dato.id;
    tNodoABB* curr = raiz;

    if(raiz == nullptr){
        raiz = new tNodoABB;
        raiz->der = nullptr;
        raiz->izq = nullptr;
        raiz->e = dato;
        raiz->id = id;
        numNodos++;
        return true;
    }

    while(true){
        if(id < curr->id){
            if(curr->izq != nullptr){
                curr = curr->izq;
            }else{
                curr->izq = new tNodoABB;
                curr->izq->izq = nullptr;
                curr->izq->der = nullptr;
                curr->izq->e = dato;
                curr->izq->id = id;
                numNodos++;
                return true;
            }
        }else if(id > curr->id){
            if(curr->der != nullptr){
                curr = curr->der;
            }else{
                curr->der = new tNodoABB;
                curr->der->izq = nullptr;
                curr->der->der = nullptr;
                curr->der->e = dato;
                curr->der->id = id;
                numNodos++;
                return true;
            }
        }else{
            return false;
        }
    }
}


bool tABB::buscar(int id, Enemigo* out) const{
    tNodoABB* curr = raiz;

    while(curr != nullptr){
        if(curr->id == id){
            if(out != nullptr) *out = curr->e;
            return true;
        }else if(id < curr->id){
            curr = curr->izq;
        }else{
            curr = curr->der;
        }
    }
    return false;
}


bool tABB::vacio() const{
    return numNodos == 0;
}

int tABB::tamanio () const{
    return numNodos;
}

void tABB::inOrden(ostream &salida) const{
    if(raiz != nullptr){
        inOrdenHelp(raiz, salida);
    }
}

void tABB::inOrdenHelp(tNodoABB* n, ostream &salida) const{
    if(n->izq != nullptr){
        inOrdenHelp(n->izq, salida);
    }

    salida << "  " << n->e << "\n";

    if(n->der != nullptr){
        inOrdenHelp(n->der, salida);
    }
}


void tABB::clear(){
    clearHelp(raiz);
    numNodos = 0;
    raiz = nullptr;
}

void tABB::clearHelp(tNodoABB* n){
        if(n == nullptr){
        return;
    }
    clearHelp(n->der);
    clearHelp(n->izq);

    delete n;
}
