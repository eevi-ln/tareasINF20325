#include "tParrafo.hpp"


/* 
* Resumen:
* 	Constructor de párrafo.
* Input:
* 	None.  *
* Output:
*	None
*/
tParrafo::tParrafo(){
    headLinea = tailLinea = new tNodoLinea;
    cantLineas = 0;
}

/* 
* Resumen:
* 	Añade una nueva linea al párrafo
* Input:
* 	tListaCaracteres &linea: linea a añadir
* Output:
*	None
*/
void tParrafo::append(const tListaCaracteres &linea){
    tNodoLinea* nuevoNodo = new tNodoLinea;
    nuevoNodo->info = linea;
    nuevoNodo->next = tailLinea->next;
    nuevoNodo->sig = NULL;
    tailLinea = nuevoNodo;
    cantLineas++;
}


void fuse(int, int);

void reflowInsert(tNodoLinea*);
void reflowErase(tNodoLinea*);

void clear();