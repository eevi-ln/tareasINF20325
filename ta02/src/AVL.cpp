#include "AVL.hpp"
#include <iostream>

tAVL::tAVL(){
    raiz = nullptr;
    numNodos = 0;
}

tAVL::~tAVL(){
    clear();
}

bool tAVL::insertar(const Carta &c){
    int id = c.id;
    tNodoAVL* curr = raiz;

    if(raiz == nullptr){
        raiz = new tNodoAVL;
        raiz->der = nullptr;
        raiz->izq = nullptr;
        raiz->c = c;
        raiz->id = id;
        raiz->altura = 0;
        numNodos++;
        return false;
    }

    while(true){
        if(item < curr->info){
            if(curr->izq != nullptr){
                curr = curr->izq;
            }else{
                curr->izq = new tNodoAVL;
                curr->izq->izq = nullptr;
                curr->izq->der = nullptr;
                curr->izq->c = c;
                curr->izq->id = id;
                numNodos++;
                return true;
            }
        }else if(item > curr->info){
            if(curr->der != nullptr){
                curr = curr->der;
            }else{
                curr->der = new tNodoAVL;
                curr->der->izq = nullptr;
                curr->der->der = nullptr;
                curr->der->c = c;
                curr->der->id = id;
                numNodos++;
                return true;
            }
        }else{
            return false;
        }
    }
}

bool tAVL::buscar(int id, Carta &out) const;

void tAVL::guardarRecorridos(ostream &salida) const;

void tAVL::clear();


void tAVL::balancear(tNodoAVL* inicio, tNodoAVL* fin){
    if(inicio == fin){
        return;
    }


}


int tAVL::altura(tNodoAVL *n) const;
int tAVL::factorBalance(tNodoAVL *n) const;

tNodoAVL* tAVL::rotDer(tNodoAVL *n); 
tNodoAVL* tAVL::rotIzq(tNodoAVL *n);
tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n);
tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n);