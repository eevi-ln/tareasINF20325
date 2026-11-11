#include "AVL.hpp"
#include <iostream>
#include <algorithm>

tAVL::tAVL(){
    raiz = nullptr;
    numNodos = 0;
    balanceado = true;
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
                balancear(raiz, curr->izq);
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
                balancear(raiz, curr->der);
                return true;
            }
        }else{
            return false;
        }
    }
}

bool tAVL::buscar(int id, Carta* out) const{
    tNodoAVL* curr = raiz;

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
/*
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

    inicio->altura = std::max(((inicio->der)?(inicio->der->altura):(0)), ((inicio->izq)?(inicio->izq->altura):(0))) +1;

    if(inicio->altura > 1 || inicio->altura < -1){
        balanceado = false;
    }
}
    */

void tAVL::balancear(tNodoAVL* inicio, tNodoAVL* fin){
    if(fin->id == inicio->id){
        fin->altura = 1;
        return;
    }

    if(fin->id > inicio->id){
        balancear(inicio->der, fin);
    }else{
        balancear(inicio->izq, fin);
    }

    inicio->altura = std::max(((inicio->der)?(inicio->der->altura):(0)), ((inicio->izq)?(inicio->izq->altura):(0))) +1;

    if(factorBalance(inicio) == -2){
        if(factorBalance(inicio->izq) == -1){
            rotDer(inicio);
        }else if(factorBalance(inicio->izq) == 1){
            rotIzqDer(inicio);
        }
    }else if(factorBalance(inicio) == 2){
        if(factorBalance(inicio->der) == -1){
            rotIzq(inicio);
        }else if(factorBalance(inicio->der) == 1){
            rotDerIzq(inicio);
        }
    }
}

int tAVL::altura(tNodoAVL *n) const{
    return n->altura;
}

int tAVL::factorBalance(tNodoAVL *n) const{
    return ((n->der)?(n->der->altura):(0)) - ((n->izq)?(n->izq->altura):(0));
}

tNodoAVL* tAVL::rotDer(tNodoAVL *n){
    std::cout << "Der n = " << n->id << std::endl;
    tNodoAVL *temp = n->izq;
    std::cout << "temp = " << temp->id << std::endl;
    n->izq = temp->der;
    std::cout << "temp->der = " << ((temp->der)?(temp->der->id):0) << std::endl;
    temp->der = n;
    print();
    if(raiz == n){
        raiz = temp;
    }
    n->altura = std::max(((n->der)?(n->der->altura):(0)), ((n->izq)?(n->izq->altura):(0))) +1;
    
    temp->altura = std::max(((temp->der)?(temp->der->altura):(0)), ((temp->izq)?(temp->izq->altura):(0))) +1;
    return temp;
}

tNodoAVL* tAVL::rotIzq(tNodoAVL *n){
    std::cout << "Izq n = " << n->id << std::endl;
    tNodoAVL *temp = n->der;
    n->der = temp->izq;
    temp->izq=n;
    if(raiz == n){
        raiz = temp;
    }
    if(n->der == nullptr){
        n->altura = n->izq->altura +1;
    }else if(n->izq == nullptr){
        n->altura = n->der->altura +1;
    }else{
        n->altura = std::max(n->der->altura, n->izq->altura) +1;
    }
    
    if(temp->der == nullptr){
        temp->altura = temp->izq->altura +1;
    }else if(temp->izq == nullptr){
        temp->altura = temp->der->altura +1;
    }else{
        temp->altura = std::max(temp->der->altura, temp->izq->altura) +1;
    }
    return temp;
}

tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n){
    n->izq = rotIzq(n->izq);
    return rotDer(n);
}

tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n){
    n->der = rotDer(n->der);
    return rotIzq(n);
}

void tAVL::print(){
    printHelp(raiz, 0);
}

void tAVL::printHelp(tNodoAVL* n, int nivel){
    if(n == nullptr) return;
    printHelp(n->der, nivel+1);

    for(int i = 0; i<8*nivel; i++){
        std::cout << "_";
    }
    //std::cout << n->id << "(" << n->altura << ")(" << factorBalance(n) << ")";
    std::cout << n->id;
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