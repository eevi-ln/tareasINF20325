#include "EstructurasAuxiliares.hpp"
#include <iostream>
//Lista enlazada

using namespace std;

nodoLista::nodoLista(){
    sig = nullptr;
    info = -1;
    peso = 0;
}

lista::lista() {
    head = tail = new nodoLista;
    tam = 0;
    visitado = false;
}

// destructor, libera la memoria asociada
lista::~lista() { 
	if(DEBUG>=1) std::cout << "\t\tantes ~lista";
	clear();
	if(DEBUG>=1) std::cout << "\t\tdespués ~lista";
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
    visitado = false;
}

void lista::append(elem item) {
    nodoLista* nuevonodoLista = new nodoLista;
    nuevonodoLista->info = item;
    nuevonodoLista->sig = tail->sig;

    tail->sig = nuevonodoLista;
    tail = nuevonodoLista;
    tam++;
}

void lista::append(elem item, int p){
    nodoLista* nuevonodoLista = new nodoLista;
    nuevonodoLista->info = item;
    nuevonodoLista->sig = tail->sig;
    nuevonodoLista->peso = p;

    tail->sig = nuevonodoLista;
    tail = nuevonodoLista;
    tam++;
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

void lista::print(std::ostream& out) {
    nodoLista* aux = head;

    if(visitado){
        out << "\033[32m";
    }
    while (aux->sig != nullptr) {
        out << "[" << aux->sig->info << "]";
        if(aux->sig != tail){
            out << "->";
        }
        aux = aux->sig;
    }
    if(visitado){
        out << "\033[0m";
    }
    out << endl;
} 

void lista::printDigrafo(std::ostream& out){
    nodoLista* aux = head;

    if(visitado){
        out << "\033[32m";
    }
    while (aux->sig != nullptr) {
        out << "[" << aux->sig->info << "]";
        if(aux->sig != tail){
            out << "-" << aux->sig->sig->peso << "->";
        }
        aux = aux->sig;
    }
    if(visitado){
        out << "\033[0m";
    }
    out << endl;
}

void lista::setPeso(elem a, int p){
    nodoLista* aux = head;
    while(aux->sig != nullptr){
        if(aux->sig->info == a){
            aux->sig->peso = p;
            return;
        }
        aux = aux->sig;
    }
    return;
}

int lista::getPeso(elem a){
    nodoLista* aux = head;
    while(aux->sig != nullptr){
        if(aux->sig->info == a){
            return aux->sig->peso;
        }
        aux = aux->sig;
    }
    return -1;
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
	if(DEBUG>=1) std::cout << "\t\t\tantes ~cola";
    clear();
	if(DEBUG>=1) std::cout << "\t\t\tantes ~cola";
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

nodoHeap::nodoHeap(){
    nodo = -1;
    distancia = -1;
}

/*
void nodoHeap::operator=(nodoHeap otro){
    nodo = otro.nodo;
    distancia = otro.distancia;
}
    */

minHeap::minHeap(int n){
    arr = new nodoHeap[n+1];
    cantNodos = 0;
}
minHeap::~minHeap(){

	if(DEBUG>=1) std::cout << "\t\t\tantes ~minHeap";
    delete[] arr;
	if(DEBUG>=1) std::cout << "\t\t\tantes ~minHeap";
}

void minHeap::insertar(elem a, int d){
    arr[cantNodos+1].nodo = a;
    arr[cantNodos+1].distancia = d;
    flotar(cantNodos+1);
    cantNodos++;
}
elem minHeap::max(){
    return arr[1].nodo;
}

elem minHeap::eliminarMax(){
    elem max = arr[1].nodo;

    arr[1] = arr[cantNodos+1];
    arr[cantNodos+1].nodo = -1;
    arr[cantNodos+1].distancia = -1;

    hundir(1);
    cantNodos--;

    return max;
}

void minHeap::flotar(int a){
    if(a==1){
        return;
    }
    if(arr[a/2].distancia > arr[a].distancia){
        nodoHeap temp = arr[a/2];
        arr[a/2] = arr[a];
        arr[a] = temp;
        flotar(a/2);
    }
}
void minHeap::hundir(int a){
    if(arr[a*2].distancia < arr[a].distancia || arr[a*2+1].distancia < arr[a].distancia){
        if(arr[a*2].distancia < arr[a*2+1].distancia && arr[a*2].nodo != -1){
            nodoHeap temp = arr[a*2];
            arr[a*2] = arr[a];
            arr[a] = temp;
            hundir(a*2);
        }else if(arr[a*2+1].distancia < arr[a*2].distancia && arr[a*2+1].nodo != -1){
            nodoHeap temp = arr[a*2+1];
            arr[a*2+1] = arr[a];
            arr[a] = temp;
            hundir(a*2+1);
        }
    }
}

void minHeap::print(std::ostream& out){
    for(int i = 1; i<cantNodos; i++){
        out << arr[i].nodo << " ";
    }
    out << endl;
}
