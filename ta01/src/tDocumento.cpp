#include "tDocumento.hpp"
#include <iostream>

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

void tDocumento::moveToPos(int pos){
	curr = head;
	while(curr->next->idParrafo != pos){
		curr = curr->next;
	}
}

int tDocumento::getCantParrafos(){
	return cantParrafos;
}

tNodoParrafo* tDocumento::get() const{
	return curr->next;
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
	while(idParrafo > cantParrafos){
		tParrafo parrafo;
		
		inicializarParrafo(parrafo, cantParrafos+1);
		
	}

	tNodoParrafo* aux = head->next;
	while(aux->idParrafo != idParrafo){
		aux = aux->next;
	}
	return aux;
}

void tDocumento::print(){
	tNodoParrafo* aux = head->next;

	for(int i = 0; i<cantParrafos; i++){
		std::cout << "--------Parrafo " << aux->idParrafo << "---------" << std::endl;

		aux->info.print();

		if(aux->next != NULL){
			aux = aux->next;
		}
	}
}

void tDocumento::inicializarParrafo(tParrafo &parrafo , int idParrafo_){
    tNodoParrafo* nuevoParrafo = new tNodoParrafo;
    nuevoParrafo->idParrafo = idParrafo_;
    nuevoParrafo->info = parrafo;

	tail->next = nuevoParrafo;
	nuevoParrafo->next = NULL;
	nuevoParrafo->prev = tail;
	tail = nuevoParrafo;
	cantParrafos++;
}

tNodoParrafo* tDocumento::getHead() const{
	return head;
};