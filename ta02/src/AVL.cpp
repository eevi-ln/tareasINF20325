#include "AVL.hpp"

tAVL::tAVL(){
    raiz = nullptr;
    numNodos = 0;
}

tAVL::~tAVL(){
    clear();
}

bool tAVL::insertar(const Carta &c){
    int id = c.id;
    tNodoAVL* curr = raiz;

    if(raiz == nullptr){
        raiz = new tNodoAVL;
        raiz->der = nullptr;
        raiz->izq = nullptr;
        raiz->c = c;
        raiz->id = id;
        raiz->altura = 1;
        numNodos++;
        return false;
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
                curr->izq->altura = 1;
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
                curr->der->altura = 1;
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

void tAVL::guardarRecorridos(ostream &salida) const{
    preOrdenHelp(salida, 0, raiz);
    salida << "\n";
    bool flag = true;
    inOrdenHelp(salida, 0, raiz, flag);
    salida << "\n";
}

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

void tAVL::clear(){
    clearHelp(raiz);
    numNodos = 0;
    raiz = nullptr;
}

void tAVL::clearHelp(tNodoAVL* n){
        if(n == nullptr){
        return;
    }
    clearHelp(n->der);
    clearHelp(n->izq);

    delete n;
}


void tAVL::balancear(tNodoAVL* inicio, tNodoAVL* fin){
    if(((inicio->der)?(inicio->der->id == fin->id):false) || ((inicio->izq)?(inicio->izq->id == fin->id):false)){
        return;
    }

    if(inicio->der == raiz || fin->id > inicio->id){
        balancear(inicio->der, fin);
        tNodoAVL* temp = inicio->der;
        temp->altura = std::max(((temp->der)?(temp->der->altura):(0)), ((temp->izq)?(temp->izq->altura):(0))) +1;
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
        temp->altura = std::max(((temp->der)?(temp->der->altura):(0)), ((temp->izq)?(temp->izq->altura):(0))) +1;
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

int tAVL::altura(tNodoAVL *n) const{
    return n->altura;
}

int tAVL::factorBalance(tNodoAVL *n) const{
    return ((n->der)?(n->der->altura):(0)) - ((n->izq)?(n->izq->altura):(0));
}

tNodoAVL* tAVL::rotDer(tNodoAVL *n){
    tNodoAVL *temp = n->izq;
    n->izq = temp->der;
    temp->der = n;
    if(raiz == n){
        raiz = temp;
    }
    n->altura = std::max(((n->der)?(n->der->altura):(0)), ((n->izq)?(n->izq->altura):(0))) +1;
    temp->altura = std::max(((temp->der)?(temp->der->altura):(0)), ((temp->izq)?(temp->izq->altura):(0))) +1;
    return temp;
}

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

tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n){
    n->izq = rotIzq(n->izq);
    return rotDer(n);
}

tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n){
    n->der = rotDer(n->der);
    return rotIzq(n);
}

void tAVL::print(){
    printHelp(raiz, 0);
}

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
