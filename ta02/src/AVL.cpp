#include "AVL.hpp"
#include <iostream>
#include <algorithm>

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
        raiz->altura = 1;
        numNodos++;
        return false;
    }

    while(true){
        if(id < curr->id){
            if(curr->izq != nullptr){
                curr = curr->izq;
            }else{
                curr->izq = new tNodoAVL;
                curr->izq->izq = nullptr;
                curr->izq->der = nullptr;
                curr->izq->c = c;
                curr->izq->id = id;
                numNodos++;
                actualizarAlturas(raiz, curr->izq);
                return true;
            }
        }else if(id > curr->id){
            if(curr->der != nullptr){
                curr = curr->der;
            }else{
                curr->der = new tNodoAVL;
                curr->der->izq = nullptr;
                curr->der->der = nullptr;
                curr->der->c = c;
                curr->der->id = id;
                numNodos++;
                actualizarAlturas(raiz, curr->der);
                return true;
            }
        }else{
            return false;
        }
    }
}

bool tAVL::buscar(int id, Carta* out) const{
    tNodoABB* curr = raiz;

    while(curr != nullptr){
        if(curr->id == id){
            if(out != nullptr) *out = curr->c;
            return true;
        }else if(id < curr->id){
            curr = curr->izq;
        }else{
            curr = curr->der;
        }
    }
    return false;
}

//void tAVL::guardarRecorridos(ostream &salida) const;

void tAVL::clear(){
    clearHelp(raiz);
    numNodos = 0;
    raiz = nullptr;
}

void tAVL::clearHelp(tNodoAVL* n){
        if(n == nullptr){
        return;
    }
    clearHelp(n->der);
    clearHelp(n->izq);

    delete n;
}


//void tAVL::balancear(tNodoAVL* inicio, tNodoAVL* fin);

void tAVL::actualizarAlturas(tNodoAVL* inicio, tNodoAVL* fin){
    if(fin->id == inicio->id){
        fin->altura = 1;
        return;
    }

    if(fin->id > inicio->id){
        actualizarAlturas(inicio->der, fin);
    }else{
        actualizarAlturas(inicio->izq, fin);
    }

    if(inicio->der == nullptr){
        inicio->altura = inicio->izq->altura +1;
    }else if(inicio->izq == nullptr){
        inicio->altura = inicio->der->altura +1;
    }else{
        
        inicio->altura = std::max(inicio->der->altura, inicio->izq->altura) +1;
    }
}

void tAVL::print(){
    printHelp(raiz, 0);
}

void tAVL::printHelp(tNodoAVL* n, int nivel){
    if(n == nullptr) return;
    printHelp(n->der, nivel+1);

    for(int i = 0; i<4*nivel; i++){
        std::cout << "_";
    }
    std::cout << n->id << "(" << n->altura << ")";
    if(n->der != nullptr && n->izq != nullptr){
        std::cout << "<";
    }else if(n->der != nullptr && n->izq == nullptr){
        std::cout << "↗";
    }else if(n->der == nullptr && n->izq != nullptr){
        std::cout << "↘";
    }
    std::cout << std::endl;

    printHelp(n->izq, nivel+1);
}

int tAVL::altura(tNodoAVL *n) const{
    return n->altura;
}
//int tAVL::factorBalance(tNodoAVL *n) const;

//tNodoAVL* tAVL::rotDer(tNodoAVL *n); 
//tNodoAVL* tAVL::rotIzq(tNodoAVL *n);
//tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n);
//tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n);
