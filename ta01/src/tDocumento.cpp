#include "tDocumento.hpp"
#include <iostream>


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
	: cantParrafos(0)
{
	head = tail = curr = new tNodoParrafo;
}

/* 
* Resumen:
* 	Destructor de tDocuemnto, borra en cascada todos
*	los tNodoParrafos que tiene almacenados en su lista
*	doblemente enlazada.
*
* Input:
* 	None.
*
* Output:
*	None.
*/
tDocumento::~tDocumento()
{
	tNodoParrafo* aux = curr = head;
	while(curr->next != nullptr)
	{
		 curr = curr->next;
		 delete aux;
		 aux = curr;
	}
	delete aux;
}

/* 
* Resumen:
* 	Mueve el current a una posicion en especifico
*
* Input:
* 	int pos: posicion a mover el current
*
* Output:
*	None.
*/
void tDocumento::moveToPos(int pos){
	curr = head;
	while(curr->next->idParrafo != pos){
		curr = curr->next;
	}
}

/* 
* Resumen:
* 	Devuelve la cantidad de parrafos
*
* Input:
* 	None.
*
* Output:
*	int, la cantidad de parrafos
*/
int tDocumento::getCantParrafos(){
	return cantParrafos;
}

/* 
* Resumen:
* 	Devuelve un puntedo al nodo actual (siguiente a current)
*
* Input:
* 	None.
*
* Output:
*	tNodoParrafo*, nodo actual
*/
tNodoParrafo* tDocumento::get() const{
	return curr->next;
}

/* 
* Resumen:
* 	Devuelve un puntero al nodo head de la lista
*
* Input:
* 	None.
*
* Output:
*	tNodoParrafo*, el puntero al nodo head
*/
tNodoParrafo* tDocumento::getHead() const{
	return head;
};

/* 
* Resumen:
* 	Entrega el puntero a la dirección del parrafo
*	de número solicitado. En caso de no existir
*	se crean todos los parrafos desde el último
*	actual hasta el de número solicitado.
*
* Input:
* 	int idParrafo : Id del parrafo al que debe 
*	apuntar el puntero retornado.
*
* Output:
*	tNodoParrafo*, Puntero al nodo del parrafo de número solicitado.
*/
tNodoParrafo* tDocumento::getOrCreatePar(int idParrafo)
{
//	std::cout<<"test1\n";
	while(idParrafo > cantParrafos){
		tParrafo parrafo;
		inicializarParrafo(parrafo, cantParrafos+1);		
	}
//	std::cout<<"test2\n";

	tNodoParrafo* aux = head->next;
	while(aux->idParrafo != idParrafo){
		aux = aux->next;
	}
//	std::cout<<"test3\n";
//	std::cout << idParrafo << " " << aux->idParrafo<< "\n";
	return aux;
}

/* 
* Resumen:
* 	Innicializa un nodo de parrafo y lo inserta al final de la lista
*
* Input:
* 	tParrafo &parrafo: el objeto de parrafo que estara en el nuevo nodo
*	int idParrafo: el id del nuevo nodo
*
* Output:
*	None.
*/
void tDocumento::inicializarParrafo(tParrafo &parrafo , int idParrafo_){
    tNodoParrafo* nuevoParrafo = new tNodoParrafo;

//	std::cout<<"test4\n";
	nuevoParrafo->prev = nuevoParrafo->next = nullptr;


    nuevoParrafo->idParrafo = idParrafo_;
    nuevoParrafo->info = parrafo;


//	std::cout<<"test5\n";
	tail->next = nuevoParrafo;
	nuevoParrafo->next = NULL;
	nuevoParrafo->prev = tail;
	tail = nuevoParrafo;
	cantParrafos++;

//	std::cout<<"test6\n";
}

/* 
* Resumen:
* 	Imprime por pantalla todo el documento, usado para debugueo.
*
* Input:
* 	None.
*
* Output:
*	None.
*/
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
