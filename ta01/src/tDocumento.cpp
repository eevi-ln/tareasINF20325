#include "tDocumento.hpp"

/* 
* Resumen:
* 	Inicializador por defecto. Deja todo vacio.
*
* Input:
* 	None.
*
* Output:
*	None.
*/
tDocumento::tDocumento()
	: pos(0), cantParrafos(0)
{
	head = tail = curr = new tNodoParrafo;
}

/* 
* Resumen:
* 	Mueve el curr al comienzo de la lista doblemente enlazada.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tDocumento::moveToStart()
{
	curr = head;
	pos = 1;
}
/* 
* Resumen:
* 	Avanza al siguiente tNodoParrafo de la lista doblemente
*	enlazada. En caso de que ya esté en el último no hace nada.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tDocumento::moveToNext()
{
	if(curr->next == nullptr) return;
	curr = curr->next;
	pos++;
}

/* 
* Resumen:
*	Entrega el puntero al tNodoParrafo donde está el curr.
*
* Input:
* 	None.
*
* Output:
*	tNodoParrafo*
*	Puntero al parrafo actual.
*/
tNodoParrafo* tDocumento::get() const
{
	return curr;
}

/* 
* Resumen:
*	Entrega el puntero al head de la lista doblemente enlazada.
*
* Input:
* 	None.
*
* Output:
*	tNodoParrafo*
*	Puntero al head.
*/
tNodoParrafo* tDocumento::getHead() const
{
	return head;
}

/* 
* Resumen:
* 	Entrega el puntero a la dirección del parrafo
*	de número solicitado. En caso de no existir
*	se crean todos los parrafos desde el último
*	actual hasta el de número solicitado.
*
* Input:
* 	int
*	idParrafo : Id del parrafo al que debe apuntar
*	el puntero retornado.
*
* Output:
*	tNodoParrafo*
*	Puntero al nodo del parrafo de número solicitado.
*/
tNodoParrafo* tDocumento::getOrCreatePar(int idParrafo)
{
//falta
}
