#include "EstructurasAuxiliares.hpp"
//Lista enlazada


tLista::tLista() {
    head = tail = curr = new tNodo;
    listSize = 0; pos = 0;
}

void tLista::clear() {
    tNodo* aux = head;
    tNodo* temp;
    while (aux != NULL) {
        temp = aux;
        aux = aux->sig;
        delete temp;
    }
    listSize = 0;
    pos = 0;
    head = tail = curr = NULL;
}

// inserta un elemento en la posición actual de la lista
int tLista::insert(tElemLista item) {
    tNodo* aux = curr->sig; //Nodo despues del curr
    curr->sig = new tNodo;
    curr->sig->info = item;
    curr->sig->sig = aux;
    if (curr == tail) tail = curr->sig;
    listSize++;
    return pos;
}

tElemLista tLista::erase() {
    if (curr == tail) {
        return -1;
    }
    tNodo* aux = curr->sig;
    curr->sig = aux->sig;
    tElemLista valor = aux->info;
    if (tail == aux) {
        tail = curr;
    }
    delete aux;
    listSize--;
    return valor;
}

int tLista::append(tElemLista item) {
    tNodo* nuevoNodo = new tNodo;
    nuevoNodo->info = item;
    nuevoNodo->sig = tail->sig;

    tail->sig = nuevoNodo;
    //nuevoNodo->sig = NULL;
    tail = nuevoNodo;
    listSize++;
    return 1;
}

void tLista::moveToStart() { 
    curr = head; 
    pos = 0; 
}
void tLista::moveToEnd() { 
    curr = tail; 
    pos = listSize; 
}
void tLista::prev() {
    tNodo* temp;
    if (curr == head) return;
    temp = head;
    while (temp->sig != curr) temp = temp->sig;
    curr = temp;
    pos--;
}

void tLista::next() { if (curr != tail) { curr = curr->sig; pos++; } }
// destructor, libera la memoria asociada
tLista::~tLista() { 
    clear();
}

int tLista::length() {
    return listSize;
}

int tLista::currPos() {
    return pos;
}

void tLista::moveToPos(int position) {
    if (position >= 0 && position <= listSize) {
        curr = head;
        for(int i = 0; i < position; i++) {
            curr = curr->sig;
        }
        pos = position;
    }
}

tElemLista tLista::getValue() {
    if (curr->sig != NULL)
        return curr->sig->info;
    return -1;
}

void tLista::print() {
    tNodo* aux = head;
    while (aux->sig != NULL) {
        if (aux == curr) {
            cout << "["<< aux->sig->info << "] "; 
        } else {
            cout << aux->sig->info << " "; 
        }
        aux = aux->sig;
    }
    if (curr == tail) {
        cout << "[] ";
    }
    cout << endl;
} 
