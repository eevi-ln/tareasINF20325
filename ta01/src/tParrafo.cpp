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

/* 
* Resumen:
* 	Si una linea tiene mas de 30 caracteres mueve los sobrantes a la siguiente linea y repite el proceso con todas las siguientes lineas en el parrafo
* Input:
* 	tNodoLinea* Plineaa: linea a la cual se le quitan los caracteres para dejarla con 30
* Output:
*	None
*/
void tParrafo::reflowPush(tNodoLinea* Plinea){
    tListaCaracteres linea = Plinea->info;
    
    if(Plinea->info.getsize() > 30){
        if(Plinea->next == NULL){
            tListaCaracteres linea2;
            this->append(linea2);
        }

        tListaCaracteres sig = Plinea->next->info;
        for(int i = Plinea->info.getsize()-1 ; i>=30; i--){
                sig.moveToStart();
                Plinea->info.moveToEnd();
                sig.insert(Plinea->info.erase());
                Plinea->info.moveToEnd();
                Plinea->info.erase();
        }

        if(sig.getsize() > 30){
            this->reflowPush(Plinea->next);
        }
    }
}

/* 
* Resumen:
* 	Si una linea tiene menos de 30 caracteres y no es la ultima linea del parrafo toma caracteres de la siguente linea hasta llegar a 30 y repite el proceso con las siguiente lineas del parrafo
* Input:
* 	tNodoLinea* Plineaa: linea a la cual se le añaden caracteres para dejarla con 30
* Output:
*	None
*/
void tParrafo::reflowPull(tNodoLinea* Plinea){
    if(Plinea->info.getsize() < 30 && Plinea->next != NULL){
        Plinea->next->info.moveToStart()
        while(Plinea->info.getsize() < 30){
            Plinea->info.append(Plinea->next->info.erase());
        }

        if(Plinea->next == tailLinea && tailLinea->info.getsize() == 0){
            tailLinea = Plinea;
            delete (tailLinea->next);
            cantLineas--;
            tailLinea->next = NULL;
        }

        if(Plinea->next != NULL){
            this->reflowPull(Plinea->next);
        }
    }
}


void clear();

void inicializarParrafo(tParrafo &parrafo , int idParrafo){
    tNodoParrafo nuevoParrafo = new tNodoParrafo;
    nuevoParrafo->id_parrafo = idParrafo;
    nuevoParrafo->info = parrafo;
}

/* 
* Resumen:
* 	Fusiona dos lineas y borra la segunda
* Input:
* 	Parrafo &parrafo : parrafo en el cual se fucionan las lineas
*   int nroL1 : numero de la linea a la cual se le apenda la otra
*   int nroL2 : numero de la linea a apendar y eliminar
* Output:
*	None
*/
void fusionarLineas(tParrafo &parrafo, int nroL1, int nroL2){ //numercion de lineas dentro de un parrafo?
    tNodoLinea* L1 = parrafo->headLinea;
    tNodoLinea* L2 = parrafo->headLinea;
    tNodoLinea* aux;
    for(int i = 0; i<nroL1; i++){
        L1 = L1->next;
    }
    for(int i = 0; i<nroL2; i++){
        L2 = L2->next;
        if(i == nroL2-2){
            aux = L2;
        }
    }
    for(int i = 0; i< L2->info->listSize; i++){
        if(L1->info->listSize == L1->info->maxSize){
            L1.resize();
        }
        (L2->info->listArray)[listSize] = (L2->info->listArray)[i];
        (L1->info->listSize)++;
        aux->next = aux->next->next;
        delete L2;
    }
}


void reflowInsertar(tParrafo &parrafo , tNodoLinea* nodoActual){

}



void reflowBorrar(tParrafo &parrafo , tNodoLinea* nodoActual);
void liberarParrafo(tParrafo &parrafo);