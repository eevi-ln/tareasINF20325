#include "Cola.hpp"
#include <iostream>

using namespace std;

tCola::tCola();
tCola::~tCola();

void tCola:: encolar(const Enemigo &dato);
Enemigo tCola::desencolar (); /* pre: !vacia() */

Enemigo tCola::frenteValue () const;/* pre: !vacia (); copia */
Enemigo& tCola::frenteRef (); /* pre: !vacia(); permite modificar el frente */

bool tCola::vacia() const;
int tCola::tamanio () const;
void tCola::clear();