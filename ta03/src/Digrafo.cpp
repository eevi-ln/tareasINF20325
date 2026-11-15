#include "Digrafo.hpp"
#include <iostream>
using namespace std;

/*
* Resumen:
*	Único constructor de digrafo, crea el digrafo
*	con la cantidad de nodos dada.
* Input:
*	int
*	n : Cantidad de nodos que tiene el grafo.
* Output:
*	None.
*/
digrafo::digrafo(int n){
    Nodos = new lista[n];
    cantNodos = n;
    cantArcos = 0;
    for(int i = 0; i<n; i   ++){
        Nodos[i].append(i);
    }
}

/*
* Resumen:
*	Destructor de digrafo. Llama a delete Nodos,
*	el cual es una lista; clase la cual tiene su
*	destructor definido. 
* Input:
*	None.
* Output:
*	None.
*/
digrafo::~digrafo(){
	if(DEBUG>=1) std::cout << "\tantes ~digrafo";
	delete Nodos;
	if(DEBUG>=1) std::cout << "\tdespués ~digrafo";
}

/*
* Resumen:
*	Entrega la cantidad de nodos que tiene el digrafo.
* Input:
*	None.
* Output:
*	int
*	Cantidad de nodos que tiene el digrafo.
*/
int digrafo::numeroNodos(){
    return cantNodos;
}

/*
* Resumen:
*	Entrega la cantidad de arcos que tiene el digrafo.
* Input:
*	None.
* Output:
*	int:
*	Cantidad de arcos que tiene el digrafo.
*/
int digrafo::numeroArcos(){
    return cantArcos;
}

/*
* Resumen:
*	Inserta el arco dirigido desde el nodo a
*	entregado hasta el nodo b, con un peso p.
*	Se hace revisión de limites de a y b.
* Input:
*	elem
*	a : nodo de origen del nuevo arco.
*	b : nodo de destin del nuevo arco.
*
*	int
*	p : peso del nuevo arco.
* Output:
*	None.
*/
void digrafo::insertarArco(elem a, elem b, int p){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].append(b,p);
        cantArcos++;
    }
}

/*
* Resumen:
*	Elimina el arco que hay entre el nodo a
*	entregado y el nodo b, usando el metodo
*	erase de la clase lista. Con este método
*	si no existe el arco simplemente no pasa
*	nada.
*	Se hace revisión de limites de a y b.
* Input:
*	elem
*	a : nodo de origen del arco a eliminar.
*	b : nodo de destino del arco a eliminar.
* Output:
*	None.
*/
void digrafo::eliminarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        if(Nodos[a].erase(b) != -1)
        	cantArcos--;
    }
}

/*
* Resumen:
*	Retorna el valor del peso del arco con origen a y 
*	destino b. Si no existe tal arco retorna -1.
* Input:
*	elem
*	a : Nodo de origen del arco.
*	b : Nodo de destino del arco.
* Output:
*	int
*	Peso del arco con origen a y destino b.
*/
int digrafo::peso(elem a, elem b){
    return Nodos[a].getPeso(b);
}

/*
* Resumen:
*	Llama al método print en cada uno de los nodos del
*	digrafo, luego estos nodos llaman a su propio print
*	imprimiendo todos los nodos a los que puede llegar.
*	Toda la salida de estos métodos es dirigida al stream
*	recibido como parámetro.
* Input:
*	std::ostream&
*	objeto output stream donde hacer la escritura del output.
* Output:
*	None.
*/
void digrafo::print(std::ostream& out){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].printDigrafo(out);
    }
}

/*
* Resumen:
*	Revisa si existe el arco con origen en el nodo dado
*	a y destino en b.
* Input:
*	elem
*	a : Nodo de origen del arco a revisar.
*	b : Nodo de destino del arco a revisar.
* Output:
*	bool
*	true : Sí existe el arco especificado.
*	false : No existe el arco.
*/
bool digrafo::arco(elem a, elem b){
    if(a == b || a < 0 || b < 0 || a >= cantNodos || b >= cantNodos){
        return false;
    }
    return Nodos[a].find(b);
}

/*
* Resumen:
*	Indica el grado (número de arcos salientes) del nodo
*	entregado.
* Input:
*	elem
*	a : Nodo a revisar.
* Output:
*	int
*	Grado del nodo indicado.
*/
int digrafo::grado(elem a){
    if(a < 0 || a >= cantNodos){
        return -1;
    }
    return Nodos[a].size() - 1;
}

/*
* Resumen:
*	Marca como visitado al nodo entregado. Si ya está
*	marcado como visitado no pasa nada.
* Input:
*	elem
*	a : Nodo al cual marcar como visitado.
* Output:
*	None.
*/
void digrafo::visitar(elem a){
    Nodos[a].visitar();
}
/*
* Resumen:
*	Marca como no visitado al nodo entregado. Si no está
*	marcado como visitado no pasa nada.
* Input:
*	elem
*	a : Nodo al cual marcar como no visitado.
* Output:
*	None.
*/
void digrafo::desvisitar(elem a){
    Nodos[a].desvisitar();
}

/*
* Resumen:
*	Indica si el nodo entregado está marcado como visitado.
* Input:
*	elem
*	a : Nodo al cual revisar.
* Output:
*	bool
*	true : Está marcado como visitado.
*	false : No está marcado como visitado.
*/
bool digrafo::estaVisitado(elem a){
    return Nodos[a].estaVisitado();
}

/*
* Resumen:
*	Marca como no visitados a todos los nodos del digrafo.
* Input:
*	None.
* Output:
*	None.
*/
void digrafo::desvisitarTodo(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].desvisitar();
    }
}

//elem* digrafo::profundidad(elem);


/*
* Resumen:
*	Realiza un recorrido a lo ancho del digrafo, partiendo
*	desde un nodo a. Para esto hace uso de una cola: se
*	encolan todos los nodos vecinos no visitados del nodo
*	actual, luego se desencola y se marca como visitado,
*	repitiendo el algoritmo desde ahí.
* Input:
*	elem
*	a : Nodo desde el cual partir el recorrido.
* Output:
*	elem*
*	arreglo dinámico donde está el recorrido resultante.
*/
elem* digrafo::ancho(elem a){
    cola q;
    elem* l = new elem[cantNodos];
    int c = 0;
    elem t;

    q.encolar(a);
    while(!q.empty()){
        l[c] = q.get();
        //cout << l[c] << ", ";
        c++;
        t = q.desencolar();
        Nodos[t].visitar();

        for(int i = 1; i<Nodos[t].size(); i++){

            if(!Nodos[Nodos[t].getValue(i)].estaVisitado()){
                q.encolar(Nodos[t].getValue(i));
                Nodos[Nodos[t].getValue(i)].visitar();
            }
        }
    }
    //cout << endl;
    return l;
}

/*
* Resumen:
*	Entrega la lista de los nodos vecinos del nodo
*	recibido como parámetro.
* Input:
*	elem
*	a : Nodo de interés.
* Output:
*	lista*
*	arreglo de nodos vecinos del nodo a.
*/
lista* digrafo::conexiones(elem a){
    return &(Nodos[a]);
}
