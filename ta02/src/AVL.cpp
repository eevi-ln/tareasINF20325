#include "AVL.hpp"

/*****
* tAVL
******
* Constructor del AVL, inicializa raiz y numNodos
******
* Input:
* None
******
* Returns:
* None
*****/
tAVL::tAVL(){
    raiz = nullptr;
    numNodos = 0;
}

/*****
* tAVL
******
* Destructor del AVL, llama a la función clear()
******
* Input:
* None
******
* Returns:
* None
*****/
tAVL::~tAVL(){
    clear();
}

/*****
* bool insertar
******
* Inserta una carta al grimorio ordenándolo por id, y rebalancea el arbol llamando a balancear()
******
* Input:
* onst Carta &c: carta a insertar
******
* Returns:
* bool: true si se inserta la carta, false si la carta ya estaba en el grimorio
*****/
bool tAVL::insertar(const Carta &c){
    int id = c.id;
    tNodoAVL* curr = raiz;

    if(raiz == nullptr){
        raiz = new tNodoAVL;
        raiz->der = nullptr;
        raiz->izq = nullptr;
        raiz->c = c;
        raiz->id = id;
        raiz->altura = 0;
        numNodos++;
        return true;
    }

    while(true){
        if(id < curr->id){
            if(curr->izq != nullptr){
                curr = curr->izq;
            }else{
                curr->izq = new tNodoAVL;
                curr->izq->izq = nullptr;
                curr->izq->der = nullptr;
                curr->izq->c = c;
                curr->izq->id = id;
                curr->izq->altura = 0;
                numNodos++;
                tNodoAVL* aux = new tNodoAVL;
                aux->der = raiz;
                aux->izq = nullptr;
                balancear(aux, curr->izq);
                delete aux;
                return true;
            }
        }else if(id > curr->id){
            if(curr->der != nullptr){
                curr = curr->der;
            }else{
                curr->der = new tNodoAVL;
                curr->der->izq = nullptr;
                curr->der->der = nullptr;
                curr->der->c = c;
                curr->der->id = id;
                curr->der->altura = 0;
                numNodos++;
                tNodoAVL* aux = new tNodoAVL;
                aux->der = raiz;
                aux->izq = nullptr;
                balancear(aux, curr->der);
                delete aux;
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
* Busca una carta por id y se lo asigna a un puntero
******
* Input:
* int id: el id de la carta a buscar
* Carta* out: puntero inicialmente vacio que termina apuntando a la carta buscada
******
* Returns:
* bool: true si encuentra a la carta, false si no la encuentra
*****/
bool tAVL::buscar(int id, Carta* out) const{
    tNodoAVL* curr = raiz;

    while(curr != nullptr){
        if(curr->id == id){
            if(out != nullptr) *out = curr->c;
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
* void guardarRecorridos
******
* Guarda el id de las cartas en recorrido pre-orden e in-orden en un flujo ostream usando helpers
******
* Input:
* ostream &salida: flujo ostream para insertar los id
******
* Returns:
* None
*****/
void tAVL::guardarRecorridos(ostream &salida) const{
    preOrdenHelp(salida, 0, raiz);
    salida << "\n";
    bool flag = true;
    inOrdenHelp(salida, 0, raiz, flag);
    salida << "\n";
}

/*****
* void preOrdenHelp
******
* Helper que va guardando el id de las cartas y su profundidad en recorrido pre-orden en un flujo ostream usando recurción
******
* Input:
* ostream &salida: flujo ostream para insertar los id y las profundidades
* int profundidad: profundidad del nodo actual, empieza en 0 y va aumentando en cada paso recursivo
* tNodoAVL* n: nodo actual, inicialmente es la raiz y va cambiando en cada paso recursivo
******
* Returns:
* None
*****/
void tAVL::preOrdenHelp(ostream &salida, int profundidad, tNodoAVL* n) const{
    if(n == nullptr) return;
    if(profundidad == 0){
        salida << n->id << "(" << profundidad << ")";
    }else{
        salida << " " << n->id << "(" << profundidad << ")";
    }

    preOrdenHelp(salida, profundidad+1, n->izq);
    preOrdenHelp(salida, profundidad+1, n->der);
}

/*****
* void inOrdenHelp
******
* Helper que va guardando el id de las cartas y su profundidad en recorrido in-orden en un flujo ostream usando recurción
******
* Input:
* ostream &salida: flujo ostream para insertar los id y las profundidades
* int profundidad: profundidad del nodo actual, empieza en 0 y va aumentando en cada paso recursivo
* tNodoAVL* n: nodo actual, inicialmente es la raiz y va cambiando en cada paso recursivo
* bool &flag: usada para diferenciar el primer id en guardarse y que no guarde un espacio de más
******
* Returns:
* None
*****/
void tAVL::inOrdenHelp(ostream &salida, int profundidad, tNodoAVL* n, bool &flag) const{
    if(n == nullptr) return;
    
    inOrdenHelp(salida, profundidad+1,n->izq, flag);

    if(flag){
        salida << n->id << "(" << profundidad << ")";
        flag = false;
    }else{
        salida << " " << n->id << "(" << profundidad << ")";
    }

    inOrdenHelp(salida, profundidad+1,n->der, flag);
}

/*****
* void clear
******
* Vacia el grimorio usando un helper e inicializa raiz y numNodos
******
* Input:
* None
******
* Returns:
* None
*****/
void tAVL::clear(){
    clearHelp(raiz);
    numNodos = 0;
    raiz = nullptr;
}

/*****
* void clearHelp
******
* Helper para vaciar el grimorio, usa recurción para recorrer el árbol en postorden y va liberando la memoria
******
* Input:
* tNodoAVL* n: nodo actual, inicialmente es la raiz y va cambiando en cada paso recursivo
******
* Returns:
* None
*****/
void tAVL::clearHelp(tNodoAVL* n){
        if(n == nullptr){
        return;
    }
    clearHelp(n->der);
    clearHelp(n->izq);

    delete n;
}

/*****
* void balancear
******
* Balancea el árbol en la rama en la que se añadió una nueva carta, busca con recurción la hoja y se va devolviendo hasta la raiz
******
* Input:
* tNodoAVL* inicio: nodo desde el cual se revisan los desvalances, al inicio es un nodo auxiliar anterior a la raiz va avanzando en cada paso recursivo
* tNodoAVL* fin: nodo hoja que acaba de ser insertado
******
* Returns:
* None
*****/
void tAVL::balancear(tNodoAVL* inicio, tNodoAVL* fin){
    if(((inicio->der)?(inicio->der->id == fin->id):false) || ((inicio->izq)?(inicio->izq->id == fin->id):false)){
        return;
    }

    if(inicio->der == raiz || fin->id > inicio->id){
        balancear(inicio->der, fin);
        tNodoAVL* temp = inicio->der;
        temp->altura = std::max(((temp->der)?(temp->der->altura):(-1)), ((temp->izq)?(temp->izq->altura):(-1))) +1;
        if(factorBalance(temp) == -2){
            if(factorBalance(temp->izq) == -1){
                inicio->der = rotDer(temp);
            }else if(factorBalance(temp->izq) == 1){
                inicio->der = rotIzqDer(temp);
            }
        }else if(factorBalance(temp) == 2){
            if(factorBalance(temp->der) == 1){
                inicio->der = rotIzq(temp);
            }else if(factorBalance(temp->der) == -1){
                inicio->der = rotDerIzq(temp);
            }
        }
    }else{
        balancear(inicio->izq, fin);
        tNodoAVL* temp = inicio->izq;
        temp->altura = std::max(((temp->der)?(temp->der->altura):(-1)), ((temp->izq)?(temp->izq->altura):(-1))) +1;
        if(factorBalance(temp) == -2){
            if(factorBalance(temp->izq) == -1){
                inicio->izq = rotDer(temp);
            }else if(factorBalance(temp->izq) == 1){
                inicio->izq = rotIzqDer(temp);
            }
        }else if(factorBalance(temp) == 2){
            if(factorBalance(temp->der) == 1){
                inicio->izq = rotIzq(temp);
            }else if(factorBalance(temp->der) == -1){
                inicio->izq = rotDerIzq(temp);
            }
        }
    }
}

/*****
* int altura
******
* Retorna la altura de un nodo dado
******
* Input:
* tNodoAVL *n: nodo del cual se quiere saber la altura
******
* Returns:
* int: la altura del nodo
*****/
int tAVL::altura(tNodoAVL *n) const{
    return n->altura;
}

/*****
* int factorBalance
******
* Retorna el factor de balance de un nodo como altura del hijo derecho menos altura del hijo izquierdo
******
* Input:
* tNodoAVL *n: nodo del cual se quiere saber su factor de balance
******
* Returns:
* int: el factor de balance del nodo
*****/
int tAVL::factorBalance(tNodoAVL *n) const{
    return ((n->der)?(n->der->altura):(-1)) - ((n->izq)?(n->izq->altura):(-1));
}

/*****
* tNodoAVL* rotDer
******
* Hace una rotación simple a la derecha en un nodo dado y actualiza las alturas de los nodos afectados
******
* Input:
* tNodoAVL *n: nodo al cual aplicarle la rotación
******
* Returns:
* tNodoAVL*: el nodo que quedó en donde estaba n
*****/
tNodoAVL* tAVL::rotDer(tNodoAVL *n){
    tNodoAVL *temp = n->izq;
    n->izq = temp->der;
    temp->der = n;
    if(raiz == n){
        raiz = temp;
    }
    n->altura = std::max(((n->der)?(n->der->altura):(-1)), ((n->izq)?(n->izq->altura):(-1))) +1;
    temp->altura = std::max(((temp->der)?(temp->der->altura):(-1)), ((temp->izq)?(temp->izq->altura):(-1))) +1;
    return temp;
}

/*****
* tNodoAVL* rotDIzq
******
* Hace una rotación simple a la izquierda en un nodo dado y actualiza las alturas de los nodos afectados
******
* Input:
* tNodoAVL *n: nodo al cual aplicarle la rotación
******
* Returns:
* tNodoAVL*: el nodo que quedó en donde estaba n
*****/
tNodoAVL* tAVL::rotIzq(tNodoAVL *n){
    tNodoAVL *temp = n->der;
    n->der = temp->izq;
    temp->izq=n;
    if(raiz == n){
        raiz = temp;
    }
    n->altura = std::max(((n->der)?(n->der->altura):(0)), ((n->izq)?(n->izq->altura):(0))) +1;
    temp->altura = std::max(((temp->der)?(temp->der->altura):(0)), ((temp->izq)?(temp->izq->altura):(0))) +1;
    return temp;
}

/*****
* tNodoAVL* rotIzqDer
******
* Hace una rotación doble a la izquierda y a la derecha en un nodo dado y actualiza las alturas de los nodos afectados
******
* Input:
* tNodoAVL *n: nodo al cual aplicarle la rotación
******
* Returns:
* tNodoAVL*: el nodo que quedó en donde estaba n
*****/
tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n){
    n->izq = rotIzq(n->izq);
    return rotDer(n);
}

/*****
* tNodoAVL* rotDerIzq
******
* Hace una rotación doble a la derecha y a la izquierda en un nodo dado y actualiza las alturas de los nodos afectados
******
* Input:
* tNodoAVL *n: nodo al cual aplicarle la rotación
******
* Returns:
* tNodoAVL*: el nodo que quedó en donde estaba n
*****/
tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n){
    n->der = rotDer(n->der);
    return rotIzq(n);
}

/*****
* void print
******
* Función para debugear, dibuja el arbol por consola usando un helper
******
* Input:
* None
******
* Returns:
* None
*****/
void tAVL::print(){
    printHelp(raiz, 0);
}

/*****
* void printHelp
******
* Hace un in-orden para dibujar el arbol recursivamente con "-" para  diferenciar niveles y "<", "↗" y "↘" para los hijos
******
* Input:
* tNodoAVL* n: nodo actual, inicialmente es la raiz
* int nivel: la profundidad del nodo actual para saber cuantos "-" imprimir, empieza en 0
******
* Returns:
* None
*****/
void tAVL::printHelp(tNodoAVL* n, int nivel){
    if(n == nullptr) return;
    printHelp(n->der, nivel+1);

    for(int i = 0; i<4*nivel; i++){
        std::cout << "_";
    }
    //std::cout << n->id << "(" << n->altura << ")(" << factorBalance(n) << ")";
    std::cout << n->id;
    if(n->der != nullptr && n->izq != nullptr){
        std::cout << "<";
    }else if(n->der != nullptr && n->izq == nullptr){
        std::cout << "↗";
    }else if(n->der == nullptr && n->izq != nullptr){
        std::cout << "↘";
    }
    std::cout << std::endl;

    printHelp(n->izq, nivel+1);
}
