#include "Cola.hpp"

tNodoCola::tNodoCola(const Enemigo& e) : dato{e}, sig{nullptr} {}

tCola::tCola() : frente{nullptr}, fin{nullptr}, tam{0} {}

tCola::~tCola() { clear(); }

void tCola:: encolar(const Enemigo &dato)
{
	tNodoCola* aux = new tNodoCola(dato);

	if(tam == 0)
	{
		frente = aux;
		fin = aux;

		tam++;
		return;
	}

	fin->sig = aux;
	fin = aux;

	tam++;
}

Enemigo tCola::desencolar()		/* pre: !vacia() */
{
	tNodoCola* aux = frente;

	frente = frente->sig;
	Enemigo resultado = aux->dato;

	delete aux;

	tam--;
	return resultado;
}

Enemigo tCola::frenteValue() const	/* pre: !vacia (); copia */
{ return frente->dato; }

Enemigo& tCola::frenteRef()		/* pre: !vacia(); permite modificar el frente */
{ return frente->dato; }

bool tCola::vacia() const
{ return tam < 1; }

int tCola::tamanio() const
{ return tam; }

void tCola::clear()
{
	tNodoCola* aux;
	while(frente != nullptr)
	{
		aux = frente->sig;
		delete frente;
		frente = aux;
	}

	tam = 0;
}
