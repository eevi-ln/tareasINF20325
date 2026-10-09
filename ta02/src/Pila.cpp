#include "Pila.hpp"
#include <iostream>

using namespace std;


tPila::tPila();
tPila::~tPila();

void tPila::push(const Carta &dato);
Carta tPila::pop(); /* pre: !vacia () */
Carta tPila::topValue () const; /* pre: !vacia() */

bool tPila::vacia() const;
int tPila::tamanio () const;
void tPila::clear();
