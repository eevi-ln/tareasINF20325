#include "ABB.hpp"
#include <iostream>

using namespace std;

tABB::tABB();
tABB::~tABB();
bool tABB::insertar(const Enemigo &dato);
bool tABB::buscar(int id, Enemigo &out) const;
bool tABB::vacio() const;

int tABB::tamanio () const;
void tABB::inOrden(ostream &salida) const;
void tABB::clear();