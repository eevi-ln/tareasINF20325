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
tNodoLinea* tParrafo::getLine(int nLinea)
{
	// falta implementar 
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
    nuevoNodo->next = NULL;
    tailLinea = nuevoNodo;
    nuevoNodo->linNum = cantLineas+1;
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
    
    if(Plinea->info.getSize() > 30){
        if(Plinea->next == NULL){
            tListaCaracteres linea2;
            this->append(linea2);
        }

        tListaCaracteres sig = Plinea->next->info;
        for(int i = Plinea->info.getSize()-1 ; i>=30; i--){
                sig.moveToStart();
                Plinea->info.moveToEnd();
                sig.insert(Plinea->info.erase());
                Plinea->info.moveToEnd();
                Plinea->info.erase();
        }

        if(sig.getSize() > 30){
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
    if(Plinea->info.getSize() < 30 && Plinea->next != NULL){
        Plinea->next->info.moveToStart();
        while(Plinea->info.getSize() < 30){
            Plinea->info.append(Plinea->next->info.erase());
        }

        if(Plinea->next == tailLinea && tailLinea->info.getSize() == 0){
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


void inicializarParrafo(tParrafo &parrafo , int idParrafo){
    tNodoParrafo* nuevoParrafo = new tNodoParrafo;
    nuevoParrafo->idParrafo = idParrafo;
    nuevoParrafo->info = parrafo;
}


/* 
* Resumen:
* 	Fusiona dos lineas y borra la segunda
* Input:
*   int nroL1 : numero de la linea a la cual se le apenda la otra
*   int nroL2 : numero de la linea a apendar y eliminar
* Output:
*	None
*/
void tParrafo::fusionarLineas(int nroL1, int nroL2){
    if(nroL1 == nroL2 || nroL1 < 1 || nroL2 < 1 || nroL1 > cantLineas || nroL2 > cantLineas) return;

    tNodoLinea* L1 = this->headLinea;
    tNodoLinea* L2 = this->headLinea;
    tNodoLinea* aux;
    for(int i = 1; i<nroL1; i++){
        L1 = L1->next;
    }
    if(nroL2 == 1){
        aux = headLinea;
    }
    for(int i = 1; i<nroL2; i++){
        if(i == nroL2-1){
            aux = L2;
        }
        L2 = L2->next;
    }

    for(int i = 0; i<L2->info.getSize(); i++){
        L1->info.moveToEnd();
        L2->info.moveToStart();

        L1->info.append(L2->info.erase());
    }

    aux->next = L2->next;
    delete L2;

    for(int i = aux->linNum; i<cantLineas-1; i++){
        aux = aux->next;
        (aux->linNum)--;
    }
    cantLineas--;

    if(L1->info.getSize() > 30){
        reflowPush(L1);
    }
}
