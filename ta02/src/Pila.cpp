#include "Pila.hpp"

tNodoPila::tNodoPila(const Carta& c) : dato{c}, sig{nullptr} {}

tPila::tPila() : tam{0}, tope{nullptr} {}

tPila::~tPila() { clear(); }

void tPila::push(const Carta &dato)
{
	tNodoPila* aux = new tNodoPila(dato);

	aux->sig = tope;
	tope = aux;

	tam++;
}

Carta tPila::pop()
{
	tNodoPila* aux = tope;

	tope = tope->sig;
	Carta result = aux->dato;

	delete aux;

	tam--;
	return result;
}

Carta tPila::topValue() const
{
	return tope->dato;
}

bool tPila::vacia() const
{
	return tam < 1;
}

int tPila::tamanio () const
{
	return tam;
}

void tPila::clear()
{
	tNodoPila* aux;
	while(tope != nullptr)
	{
		aux = tope->sig;
		delete tope;
		tope = aux;
	}

	tam = 0;
}
