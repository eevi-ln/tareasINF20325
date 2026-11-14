#include "EstructurasAuxiliares.hpp"
#include <iostream>
//Lista enlazada

using namespace std;

nodoLista::nodoLista(){
    sig = nullptr;
    info = -1;
}

lista::lista() {
    head = tail = new nodoLista;
    tam = 0;
    visitado = no;
}

void lista::clear() {
    nodoLista* aux = head;
    nodoLista* temp;
    while (aux != nullptr) {
        temp = aux;
        aux = aux->sig;
        delete temp;
    }
    tam = 0;
    head = tail = nullptr;
    visitado = no;
}

int lista::append(elem item) {
    nodoLista* nuevonodoLista = new nodoLista;
    nuevonodoLista->info = item;
    nuevonodoLista->sig = tail->sig;

    tail->sig = nuevonodoLista;
    tail = nuevonodoLista;
    tam++;
    return 1;
}

elem lista::erase(elem item) {
    nodoLista* aux = head;
    while(aux->sig != nullptr){
        if(aux->sig->info == item){
            nodoLista* temp = aux->sig;

            if(temp == tail){
                tail = aux;
                aux->sig = nullptr;
                delete temp;
            }else{
                aux->sig = temp->sig;
                delete temp;
            }
            tam--;
            return item;
        }
    }
    return -1;
}

bool lista::find(elem item){
    nodoLista* aux = head;
    while(aux->sig != nullptr){
        if(aux->sig->info == item){
            return true;
        }
        aux = aux->sig;
    }
    return false;
}


// destructor, libera la memoria asociada
lista::~lista() { 
    clear();
}

int lista::size() {
    return tam;
}

elem lista::getValue(unsigned int i) {
    if(i<0 || i>=tam){
        return -1;
    }
    nodoLista* aux = head;
    while(i--){
        aux = aux->sig;
    }
    return aux->sig->info;
}

void lista::print() {
    nodoLista* aux = head;

    if(visitado){
        cout << "\033[32m";
    }
    while (aux->sig != nullptr) {
        cout << "[" << aux->sig->info << "]";
        if(aux->sig != tail){
            cout << "->";
        }
        aux = aux->sig;
    }
    if(visitado){
        cout << "\033[0m";
    }
    cout << endl;
} 

void lista::visitar(){
    visitado = true;
}

void lista::desvisitar(){
    visitado = false;
}

bool lista::estaVisitado(){
    return visitado;
}

nodoCola::nodoCola(){
    sig = nullptr;
    info = -1;
}

cola::cola(){
    frente = fin = nullptr;
    tam = 0;
}
cola::~cola(){
    clear();
}

void cola::encolar(elem a){
    if(tam == 0){
        frente = new nodoCola;
        fin = frente;
        frente->info = a;
        frente->sig = nullptr;
    }else{
        nodoCola* temp = new nodoCola;
        temp->info = a;
        temp->sig = nullptr;
        fin->sig = temp;
        fin = temp;
    }
    tam++;
}

elem cola::desencolar(){
    if(tam){
        nodoCola* temp = frente;
        frente = frente->sig;
        elem t = temp->info;
        delete temp;
        tam--;
        return t;
    }
    return -1;
}
elem cola::get(){
    return (!tam?-1:frente->info);
}

int cola::size(){
    return tam;
}

bool cola::empty(){
    return tam == 0;
}

void cola::clear(){
    nodoCola* temp = frente;
    nodoCola* aux;

    while(tam--){
        aux = temp->sig;
        delete temp;
        temp = aux;
    }
    tam = 0;
}