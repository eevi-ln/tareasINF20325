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
    headLinea = tailLinea = curr = new tNodoLinea;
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
    tailLinea->next = nuevoNodo;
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
    if(Plinea->info.getSize() > 30){
        if(Plinea->next == NULL){
            tListaCaracteres linea2;
            this->append(linea2);
        }
        for(int i = Plinea->info.getSize()-1 ; i>=30; i--){
            Plinea->next->info.moveToStart();
            Plinea->info.moveToEnd();
            Plinea->next->info.insert(Plinea->info.erase());
        }

        if(Plinea->next->info.getSize() > 30){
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
        while(Plinea->info.getSize() < 30 && Plinea->next->info.getSize() > 0){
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
    if(nroL1 == nroL2 || nroL1 < 1 || nroL2 < 1 || nroL1 > cantLineas || nroL2 > cantLineas) { std::cout << " test 0 "; return;}
    
    std::cout << " test -1 ";
    tNodoLinea* L1 = headLinea->next;
    tNodoLinea* L2 = headLinea->next;
    tNodoLinea* aux;
    while(L1->linNum != nroL1){
        L1 = L1->next;
    }

	std::cout << " test 1 ";
    if(nroL2 == 1){
        aux = headLinea;
    }
    while(L2->linNum != nroL2){
        if(L2->linNum == nroL2-1){
            aux = L2;
        }
        L2 = L2->next;
    }

    
	std::cout << " test 2 ";
    int a = L2->info.getSize();
    for(int i = 0; i<a; i++){
        L1->info.moveToEnd();
        L2->info.moveToStart();

        L1->info.append(L2->info.erase());
    }

    aux->next = L2->next;
    delete L2;

	std::cout << " test 3 " << endl;
    for(int i = aux->linNum; i<cantLineas-1; i++){
        aux = aux->next;
        (aux->linNum)--;
    }
    cantLineas--;

    std::cout << " ______________________________antes reflow______________________________" << endl;
    this->print();
    if(L1->info.getSize() > 30){
        reflowPush(L1);
    }
    std::cout << "______________________________despues reflow______________________________\n";
    this->print();

}

tNodoLinea* tParrafo::getLine(int pos) const{
    if(pos < 1 || pos > cantLineas) return nullptr;
    tNodoLinea* aux = headLinea;
    while(aux->linNum != pos){
        aux = aux->next;
    }
    return aux;
}

int tParrafo::getCantLineas(){
    return cantLineas;
}

void tParrafo::print(){
    
    tNodoLinea* aux = headLinea->next;
    for(int i = 0; i<cantLineas; i++){
        
        aux->info.print();

        
        if(aux->next != NULL){
            aux = aux->next;
        }
    }
}

tNodoLinea* tParrafo::getHead() const{
    return headLinea;
}
