#include "tDocumento.hpp"

//bool tDocumento::tDocumento()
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

//bool tDocumento::getOrCreatePar()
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
