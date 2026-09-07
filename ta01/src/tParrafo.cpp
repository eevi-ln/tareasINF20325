#include "tParrafo.hpp"

/* 
* Resumen:
* 	Constructor de párrafo.
* Input:
* 	None.
* Output:
*	None.
*/
tParrafo::tParrafo(){
    headLinea = tailLinea = new tNodoLinea;
    headLinea->next = nullptr;
    cantLineas = 0;
    headLinea->linNum = 0;
}

/* 
* Resumen:
* 	Destructor de parrafo, recorre todos los nodos liberando la memoria.
* Input:
* 	None.
* Output:
*	None.
*/
tParrafo::~tParrafo(){
    tNodoLinea* aux = headLinea;
    tNodoLinea* temp = aux;
    while(aux != tailLinea){
        aux = temp->next;
        delete temp;
        temp = aux;
    }
    delete temp;
}

/* 
* Resumen:
* 	Devuelve un puntero al nodo headLinea de la lista.
* Input:
* 	None.
* Output:
*	tNodoLinea*, el puntero al headLinea.
*/
tNodoLinea* tParrafo::getHead() const{
    return headLinea;
}

/* 
* Resumen:
* 	Devuelve un puntero a un nodo de linea especifico.
* Input:
* 	int pos: posicion de la linea a retornar.
* Output:
*	tNodoLinea*, el puntero al nodo pedido.
*/
tNodoLinea* tParrafo::getLine(int pos) const{
    if(pos < 1 || pos > cantLineas) return nullptr;
//    std::cout << "test1\n";
    tNodoLinea* aux = headLinea;
//    std::cout<< headLinea->linNum<<"\n";
//    std::cout << "test2\n";
    while(aux->linNum != pos){
//    	std::cout << "test3\n";
        aux = aux->next;
    }
//    std::cout << "test4\n";
    return aux;
}

/* 
* Resumen:
* 	Inicializa un nodo de linea y la añade al párrafo.
* Input:
* 	tListaCaracteres &linea: linea que estara en el nuevo nodo.
* Output:
*	None.
*/
void tParrafo::append(const tListaCaracteres *linea){
    tNodoLinea* nuevoNodo = new tNodoLinea;
//    std::cout << "APPEND 1\n";
    nuevoNodo->next = NULL;

//    std::cout << "APPEND 2\n";
    nuevoNodo->linNum = cantLineas+1;


//    std::cout << "APPEND 3\n";
    nuevoNodo->info = *linea;

//    std::cout << "APPEND 4\n";

//    std::cout<<tailLinea->info.getSize()<<"\n";

//    std::cout << "APPEND 5\n";
    tailLinea->next = nuevoNodo;

//    std::cout << "APPEND 6\n";
    tailLinea = nuevoNodo;
    
//    std::cout << "APPEND 7\n";
    cantLineas++;
}

/* 
* Resumen:
* 	Si una linea tiene mas de 30 caracteres mueve
*   los sobrantes a la siguiente linea y repite el
*   proceso con todas las siguientes lineas en el
*   parrafo.
*
* Input:
* 	tNodoLinea* Plineaa: linea a la cual se le
*   quitaran los caracteres para dejarla con 30.
* Output:
*	None
*/
void tParrafo::reflowPush(tNodoLinea* Plinea){
    if(Plinea->info.getSize() > 30){
        if(Plinea->next == nullptr){
            tListaCaracteres linea2;
            this->append(&linea2);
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
* 	Si una linea tiene menos de 30 caracteres y
*   no es la ultima linea del parrafo toma caracteres
*   de la siguente linea hasta llegar a 30 y repite
*   el proceso con las siguiente lineas del parrafo.

* Input:
* 	tNodoLinea* Plineaa: linea a la cual se le añaden
*   caracteres para dejarla con 30.
* Output:
*	None
*/
void tParrafo::reflowPull(tNodoLinea* Plinea){
    if(Plinea->info.getSize() < 30 && Plinea->next != nullptr){
        
        Plinea->next->info.moveToStart();
        while(Plinea->info.getSize() < 30 && Plinea->next->info.getSize() > 0){
            Plinea->info.append(Plinea->next->info.erase());
            
        }

        if(Plinea->next == tailLinea && tailLinea->info.getSize() == 0){
            tailLinea = Plinea;
            delete (tailLinea->next);
            cantLineas--;
            tailLinea->next = nullptr;
        }
        
        if(Plinea->next != nullptr){
            
            this->reflowPull(Plinea->next);
        }
    }
}

/* 
* Resumen:
* 	Fusiona dos lineas y borra la segunda.
* Input:
*   int nroL1 : numero de la linea a la cual se le apenda la otra.
*   int nroL2 : numero de la linea a apendar y eliminar.
* Output:
*	None.
*/
void tParrafo::fusionarLineas(int nroL1, int nroL2){
    if(nroL1 == nroL2 || nroL1 < 1 || nroL2 < 1 || nroL1 > cantLineas || nroL2 > cantLineas) { std::cout << " test 0 "; return;}
    
    tNodoLinea* L1 = headLinea->next;
    tNodoLinea* L2 = headLinea->next;
    tNodoLinea* aux;
    while(L1->linNum != nroL1){
        L1 = L1->next;
    }

    if(nroL2 == 1){
        aux = headLinea;
    }
    while(L2->linNum != nroL2){
        if(L2->linNum == nroL2-1){
            aux = L2;
        }
        L2 = L2->next;
    }

    
    int a = L2->info.getSize();
    for(int i = 0; i<a; i++){
        L1->info.moveToEnd();
        L2->info.moveToStart();

        L1->info.append(L2->info.erase());
    }

    aux->next = L2->next;
    if(L2 == tailLinea) tailLinea = aux;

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

/* 
* Resumen:
* 	Devuelve la cantidad de lineas en el parrafo.
* Input:
*   None.
* Output:
*	int, cantidad de lineas.
*/
int tParrafo::getCantLineas(){
    return cantLineas;
}

/* 
* Resumen:
* 	Imprime en pantalla todo el parrafo, usado para debugueo.
* Input:
*   None.
* Output:
*	None.
*/
void tParrafo::print(){
    
    tNodoLinea* aux = headLinea->next;
    for(int i = 0; i<cantLineas; i++){
        
        aux->info.print();

        
        if(aux->next != nullptr){
            aux = aux->next;
        }
    }
}

tParrafo& tParrafo::operator=(const tParrafo& otra){
    if (this == &otra) {
        return *this;
    }

    tNodoLinea* aux = headLinea;
    tNodoLinea* temp = aux;
    while(aux != tailLinea){
        aux = temp->next;
        delete temp;
        temp = aux;
    }
    delete temp;

    headLinea = tailLinea =  new tNodoLinea;

    headLinea->next = nullptr;
    headLinea->linNum = 0;

    aux = otra.headLinea;
    for(int i = 0; i<otra.cantLineas; i++){
        tNodoLinea* nuevo = new tNodoLinea;
        nuevo->linNum = aux->next->linNum;
        nuevo->info = aux->next->info;

	    nuevo->next = nullptr;
        tailLinea->next = nuevo;


        aux = aux->next;
        tailLinea = tailLinea->next;
    }
	this->cantLineas = otra.cantLineas;

    return *this;
}
