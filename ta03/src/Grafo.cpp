#include "Grafo.hpp"

/*
* Resumen:
*	Único constructor de grafo, crea el grafo
*	con la cantidad de nodos dada.
* Input:
*	int
*	n : Cantidad de nodos que tiene el grafo.
* Output:
*	None.
*/
grafo::grafo(int n){
    Nodos = new lista[n];
    cantNodos = n;
    cantArcos = 0;
    for(int i = 0; i<n; i++){
        Nodos[i].append(i);
    }
}

/*
* Resumen:
*	Destructor de grafo. Llama a delete Nodos,
*	el cual es una lista; clase la cual tiene su
*	destructor definido. 
* Input:
*	None.
* Output:
*	None.
*/
grafo::~grafo(){
	if(DEBUG>=1) std::cout << "\tantes ~grafo";
    delete Nodos;
	if(DEBUG>=1) std::cout << "\tdespués ~grafo";
}

/*
* Resumen:
*	Entrega la cantidad de nodos que tiene el grafo.
* Input:
*	None.
* Output:
*	int
*	Cantidad de nodos que tiene el grafo.
*/
int grafo::numeroNodos(){
    return cantNodos;
}

/*
* Resumen:
*	Entrega la cantidad de arcos que tiene el grafo.
* Input:
*	None.
* Output:
*	int:
*	Cantidad de arcos que tiene el grafo.
*/
int grafo::numeroArcos(){
    return cantArcos;
}

/*
* Resumen:
*	Inserta el arco entre el nodo a y el b.
*	Para implementar la insensibilidad de dirección
*	simplemente se agrega el arco (a,b) y el (b,a)
*	Se hace revisión de limites de a y b.
* Input:
*	elem
*	a : Primer nodo del nuevo arco
*	b : Segundo nodo del nuevo arco.
* Output:
*	None.
*/
void grafo::insertarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        Nodos[a].append(b);
        Nodos[b].append(a);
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
*	Para implementar la insensibilidad de dirección
*	simplemente se elimina el arco (a,b) y el (b,a)
*	Se hace revisión de limites de a y b.
* Input:
*	elem
*	a : Primer nodo del arco a eliminar.
*	b : Segundo nodo del arco a eliminar.
* Output:
*	None.
*/
void grafo::eliminarArco(elem a, elem b){
    if(!(a<0 || b<0 || a >= cantNodos || b >= cantNodos)){
        if(Nodos[a].erase(b) != -1 && Nodos[b].erase(a) != -1)
	        cantArcos--;
    }
}

/*
* Resumen:
*	Llama al método print en cada uno de los nodos del
*	grafo, luego estos nodos llaman a su propio print
*	imprimiendo todos los nodos a los que puede llegar.
*	Toda la salida de estos métodos es dirigida al stream
*	recibido como parámetro.
* Input:
*	std::ostream&
*	objeto output stream donde hacer la escritura del output.
* Output:
*	None.
*/
void grafo::print(std::ostream& out){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].print(out);
    }
}

/*
* Resumen:
*	Revisa si existe el arco entre a y b
* Input:
*	elem
*	a : Primer nodo del arco a revisar.
*	b : Segundo nodo del arco a revisar.
* Output:
*	bool
*	true : Sí existe el arco especificado.
*	false : No existe el arco.
*/
bool grafo::arco(elem a, elem b){
    if(a == b || a < 0 || b < 0 || a >= cantNodos || b >= cantNodos){
        return false;
    }
    return Nodos[a].find(b);
}

/*
* Resumen:
*	Indica el grado (número de arcos entrantes) del nodo
*	entregado.
* Input:
*	elem
*	a : Nodo a revisar.
* Output:
*	int
*	Grado del nodo indicado.
*/
int grafo::grado(elem a){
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
void grafo::visitar(elem a){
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
void grafo::desvisitar(elem a){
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
bool grafo::estaVisitado(elem a){
    return Nodos[a].estaVisitado();
}

/*
* Resumen:
*	Marca como no visitados a todos los nodos del grafo.
* Input:
*	None.
* Output:
*	None.
*/
void grafo::desvisitarTodo(){
    for(int i = 0; i<cantNodos; i++){
        Nodos[i].desvisitar();
    }
}

//elem* grafo::profundidad(elem);

/*
* Resumen:
*	Realiza un recorrido a lo ancho del grafo, partiendo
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
elem* grafo::ancho(elem a){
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
*	Función helper para la función logística de sugerir rutas
*	alternativas. Partiendo desde el centro de interés se agregan
*	a una cola todos los nodos vecinos (a 1 de distancia mínima) y
*	se marcan como visitados.
*	Luego si se consideran los vecinos no marcados como visitados
*	de cada elemento de esta cola, se tienen entonces todos los
*	nodos que están a 2 arcos exáctamente del centro de interés.
*	Se guardan estos nodos en una lista y se retorna.
* Input:
*	elem
*	a : Nodo de interés del cual se quieren conocer las "rutas
*	alternativas":
* Output:
*	lista*
*	Puntero a la lista que fue llenada con los nodos que cumplen
*	la condición.
*/
lista* grafo::sugerirHelp(elem a){
    desvisitarTodo();
    visitar(a);

    cola q;
    for(int i = 1; i<Nodos[a].size(); i++){
        visitar(Nodos[a].getValue(i));
        q.encolar(Nodos[a].getValue(i));
    }

    lista* L = new lista;
    while(q.size()){
        elem b = q.desencolar();

        for(int i = 1; i<Nodos[b].size(); i++){
            if(!estaVisitado(Nodos[b].getValue(i))){
                L->append(Nodos[b].getValue(i));
                visitar(Nodos[b].getValue(i));
            }
        }
    }
    return L;
}
