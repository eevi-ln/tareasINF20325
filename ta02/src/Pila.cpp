#include "Pila.hpp"


/*****
* tNodoPila
******
* Constructor del nodo de pila, inicializa la carta y el puntero a la siguiente 
******
* Input:
* const Carta& c: la carta del nodo
******
* Returns:
* None
*****/
tNodoPila::tNodoPila(const Carta& c) : dato{c}, sig{nullptr} {}


/*****
* tPila
******
* Constructor de la pila, inicializa tam y tope
******
* Input:
* None
******
* Returns:
* None
*****/
tPila::tPila() : tam{0}, tope{nullptr} {}

/*****
* ~tPila
******
* Destructor de la pila, llama a la función clear()
******
* Input:
* None
******
* Returns:
* None
*****/
tPila::~tPila() { clear(); }

/*****
* void push
******
* Añade una carta al mazo
******
* Input:
* const Carta &dato: carta a añadir
******
* Returns:
* None
*****/
void tPila::push(const Carta &dato)
{
	tNodoPila* aux = new tNodoPila(dato);

	aux->sig = tope;
	tope = aux;

	tam++;
}

/*****
* Carta pop
******
* Saca una Carta del mazo
******
* Input:
* None
******
* Returns:
* Carta: la carta que sacó
*****/
Carta tPila::pop()
{
	tNodoPila* aux = tope;

	tope = tope->sig;
	Carta result = aux->dato;

	delete aux;

	tam--;
	return result;
}

/*****
* Carta topValue
******
* Devuelve la Carta de arriba del mazo
******
* Input:
* None
******
* Returns:
* Carta: la Carta de arriba
*****/
Carta tPila::topValue() const
{
	return tope->dato;
}

/*****
* bool vacia
******
* Indica si el mazo está vacio
******
* Input:
* None
******
* Returns:
* bool: true si está vacio, false si no
*****/
bool tPila::vacia() const
{
	return 2*tam < 2;
}

/*****
* int tamanio
******
* Indica el tamaño del mazo
******
* Input:
* None
******
* Returns:
* int: el tamaño del mazo
*****/
int tPila::tamanio () const
{
	return tam;
}

/*****
* void clear
******
* Vacia el mazo iterarivamente liberando la memoria
******
* Input:
* None
******
* Returns:
* None
*****/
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
