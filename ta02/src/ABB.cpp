#include "ABB.hpp"


/*****
* tABB
******
* Constructor del ABB, inicializa raiz y numNodos
******
* Input:
* None
******
* Returns:
* None
*****/
tABB::tABB(){
    raiz = nullptr;
    numNodos = 0;
}


/*****
* ~tABB
******
* Destructor del ABB, llama a la función clear()
******
* Input:
* None
******
* Returns:
* None
*****/
tABB::~tABB(){
    clear();
}


/*****
* bool insertar
******
* Inserta un enemigo al bestiario ordenándolo por id
******
* Input:
* const Enemigo &dato: el enemigo a insertar
******
* Returns:
* bool: true si se inserta el enemigo, false si el enemigo ya estaba en el bestiario
*****/
bool tABB::insertar(const Enemigo &dato){
    int id = dato.id;
    tNodoABB* curr = raiz;

    if(raiz == nullptr){
        raiz = new tNodoABB;
        raiz->der = nullptr;
        raiz->izq = nullptr;
        raiz->e = dato;
        raiz->id = id;
        numNodos++;
        return true;
    }

    while(true){
        if(id < curr->id){
            if(curr->izq != nullptr){
                curr = curr->izq;
            }else{
                curr->izq = new tNodoABB;
                curr->izq->izq = nullptr;
                curr->izq->der = nullptr;
                curr->izq->e = dato;
                curr->izq->id = id;
                numNodos++;
                return true;
            }
        }else if(id > curr->id){
            if(curr->der != nullptr){
                curr = curr->der;
            }else{
                curr->der = new tNodoABB;
                curr->der->izq = nullptr;
                curr->der->der = nullptr;
                curr->der->e = dato;
                curr->der->id = id;
                numNodos++;
                return true;
            }
        }else{
            return false;
        }
    }
}


/*****
* bool buscar
******
* Busca un enemigo por id y se lo asigna a un puntero
******
* Input:
* int id: el id del enemigo a buscar
* Enemigo* out: puntero inicialmente vacio que termina apuntando al enemigo buscado
******
* Returns:
* bool: true si encuentra al enemigo, false si no lo encuentra
*****/
bool tABB::buscar(int id, Enemigo* out) const{
    tNodoABB* curr = raiz;

    while(curr != nullptr){
        if(curr->id == id){
            if(out != nullptr) *out = curr->e;
            return true;
        }else if(id < curr->id){
            curr = curr->izq;
        }else{
            curr = curr->der;
        }
    }
    return false;
}

/*****
* bool vacio
******
* Indica si el bestiario está vacio mediante numNodos
******
* Input:
* None
******
* Returns:
* bool: true si numNodos es igual a 0, false si no
*****/
bool tABB::vacio() const{
    return numNodos == 0;
}

/*****
* int tamanio
******
* Indica el tamaño del bestiario mediante numNodos
******
* Input:
* None
******
* Returns:
* int: el tamaño del bestiario (numNodos)
*****/
int tABB::tamanio () const{
    return numNodos;
}

/*****
* void inOrden
******
* Usa un helper para recorrer el bestiario en in-orden e insertar los id en un flujo ostream
******
* Input:
* ostream &salida: flujo ostream para insertar los id
******
* Returns:
* None
*****/
void tABB::inOrden(ostream &salida) const{
    if(raiz != nullptr){
        inOrdenHelp(raiz, salida);
    }
}

/*****
* void inOrdenHelp
******
* Helper para recorrer el bestiario en inOrden e insertar los id en un flujo ostream, usa recurción para ir avanzando en el árbol
******
* Input:
* tNodoABB* n: nodo actual, inicialmente es la raiz y va cambiando en cada paso recursivo
* ostream &salida: flujo ostream para insertar los id
******
* Returns:
* None
*****/
void tABB::inOrdenHelp(tNodoABB* n, ostream &salida) const{
    if(n->izq != nullptr){
        inOrdenHelp(n->izq, salida);
    }

    salida << "  " << n->e << "\n";

    if(n->der != nullptr){
        inOrdenHelp(n->der, salida);
    }
}

/*****
* void clear
******
* Vacia el bestiario usando un helper e inicializa raiz y numNodos
******
* Input:
* None
******
* Returns:
* None
*****/
void tABB::clear(){
    clearHelp(raiz);
    numNodos = 0;
    raiz = nullptr;
}

/*****
* void clearHelp
******
* Helper para vaciar el bestiario, usa recurción para recorrer el árbol en postorden y va liberando la memoria
******
* Input:
* tNodoABB* n: nodo actual, inicialmente es la raiz y va cambiando en cada paso recursivo
******
* Returns:
* None
*****/
void tABB::clearHelp(tNodoABB* n){
        if(n == nullptr){
        return;
    }
    clearHelp(n->der);
    clearHelp(n->izq);

    delete n;
}
