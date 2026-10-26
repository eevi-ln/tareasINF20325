#include "Cola.hpp"

/*****
* tNodoCola
******
* Constructor de nodo de cola, inicializa el enemigo y el puntero al siguiente
******
* Input:
* const Enemigo& e: el enemigo del nodo
******
* Returns:
* None
*****/
tNodoCola::tNodoCola(const Enemigo& e) : dato{e}, sig{nullptr} {}

/*****
* tCola
******
* Constructor de la cola, inicializa frente, fin y tam
******
* Input:
* None
******
* Returns:
* None
*****/
tCola::tCola() : frente{nullptr}, fin{nullptr}, tam{0} {}

/*****
* ~tCola
******
* Destructor de la cola, llama a la función clear()
******
* Input:
* None
******
* Returns:
* None
*****/
tCola::~tCola() { clear(); }

/*****
* void encolar
******
* Añade un enemigo a la horda
******
* Input:
* const Enemigo &dato: enemigo a añadir
******
* Returns:
* None
*****/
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

/*****
* Enemigo desencolar
******
* Saca un enemigo de la horda
******
* Input:
* None
******
* Returns:
* Enemigo: el enemigo que sacó
*****/
Enemigo tCola::desencolar()		/* pre: !vacia() */
{
	tNodoCola* aux = frente;

	frente = frente->sig;
	Enemigo resultado = aux->dato;

	delete aux;

	tam--;
	return resultado;
}

/*****
* Enemigo frenteValue
******
* Devuelve el enemigo de enfrente de la horda
******
* Input:
* None
******
* Returns:
* Enemigo: el enemigo de enfrente
*****/
Enemigo tCola::frenteValue() const	/* pre: !vacia (); copia */
{ return frente->dato; }

/*****
* Enemigo& frenteRef
******
* Devuelve el enemigo de enfrente por referencia para poder modificarlo
******
* Input:
* None
******
* Returns:
* Enemigo&: refernecia al enemigo de enfrente
*****/
Enemigo& tCola::frenteRef()		/* pre: !vacia(); permite modificar el frente */
{ return frente->dato; }

/*****
* bool vacia
******
* Indica si la horda está vacia
******
* Input:
* None
******
* Returns:
* bool: true si está vacia, false si no
*****/
bool tCola::vacia() const
{ return tam < 1; }

/*****
* int tamanio
******
* Indica el tamaño de la horda
******
* Input:
* None
******
* Returns:
* int: el tamaño de la horda
*****/
int tCola::tamanio() const
{ return tam; }

/*****
* void clear
******
* Vacia la horda iterarivamente liberando la memoria
******
* Input:
* None
******
* Returns:
* None
*****/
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
