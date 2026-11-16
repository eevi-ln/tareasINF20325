#include "EstructurasAuxiliares.hpp"

//=-=-=-LISTA ENLAZADA=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

/*
* Resumen:
*	Constructor de nodoLista, no tiene ningún sig asociado.
* Input:
*	None.
* Output:
*	None.
*/
nodoLista::nodoLista()
{
	sig = nullptr;
	info = -1;
	peso = 0;
}

/*
* Resumen:
*	Constructor de lista simplemente enlazada de nodos. Inicia
*	con tamaño 0 y se marca como no visitado.
* Input:
*	None.
* Output:
*	None.
*/
lista::lista()
{
	head = tail = new nodoLista;
	tam = 0;
	visitado = false;
}

/*
* Resumen:
*	Destructor de la lista simplemente enlazada. Llama al método
*	clear(), este se encarga de la liberación de memoria.
* Input:
*	None.
* Output:
*	None.
*/
lista::~lista()
{
	if(DEBUG>=1) std::cout << "\t\tantes ~lista";
	clear();
	if(DEBUG>=1) std::cout << "\t\tdespués ~lista";
}

/*
* Resumen:
*	Recorre todos los nodos de la lista simplemente enlazada
*	partiendo desde la head. Avanza y borra el nodo anterior.
* Input:
*	None.
* Output:
*	None.
*/
void lista::clear()
{
	nodoLista* aux = head;
	nodoLista* temp;

	while (aux != nullptr)
	{
		temp = aux;
		aux = aux->sig;
		delete temp;
	}

	tam = 0;
	head = tail = nullptr;
	visitado = false;
}

/*
* Resumen:
*	Agrega un elemento al final de la lista. Osea lo agrega
* 	como el siguiente a la tail, y luego lo establece como
*	la tail. Esta implementación es para una lista utilizada
*	en un grafo no digrafo, y por lo tanto no recibe peso.
* Input:
*	elem
*	item : elemento para el cual se crea un nodo para poder
*	agregarlo a la lista.
* Output:
*	None.
*/
void lista::append(elem item)
{
	nodoLista* nuevonodoLista = new nodoLista;
	nuevonodoLista->info = item;
	nuevonodoLista->sig = tail->sig;
	
	tail->sig = nuevonodoLista;
	tail = nuevonodoLista;
	tam++;
}

/*
* Resumen:
*	Agrega un elemento al final de la lista. Osea lo agrega
* 	como el siguiente a la tail, y luego lo establece como
*	la tail. Esta implementación es para una lista utilizada
*	en un digrafo y por lo tanto recibe peso.
*	
* Input:
*	elem
*	item : elemento para el cual se crea un nodo para poder
*	agregarlo a la lista.
*	
*	int
*	p : peso a asignarle al nodo creado para lista.
* Output:
*	None.
*/
void lista::append(elem item, int p)
{
	nodoLista* nuevonodoLista = new nodoLista;
	nuevonodoLista->info = item;
	nuevonodoLista->sig = tail->sig;
	nuevonodoLista->peso = p;
	
	tail->sig = nuevonodoLista;
	tail = nuevonodoLista;
	tam++;
}

/*
* Resumen:
*	Borra el nodo con el atributo info igual al entregado.
*	Redirige el sig del nodo que venía antes al que estaba
*	después del nodo eliminado.
*	Si no existe un nodo con el atributo info igual al
*	elemento a borrar, simplemente no pasa nada.
* Input:
*	elem
*	item : Elemento a eliminar de la lista.
* Output:
*	elem
*	Retorna -1 si no se encontró el elemento a borrar.
*	Retorna el mismo item entregado si se borra
*	satisfactoriamente.
*/
elem lista::erase(elem item)
{
	nodoLista* aux = head;
	while(aux->sig != nullptr)
	{
		if(aux->sig->info == item)
		{
			nodoLista* temp = aux->sig;
			
			if(temp == tail)
			{
				tail = aux;
				aux->sig = nullptr;
				delete temp;
			}
			else
			{
				aux->sig = temp->sig;
				delete temp;
			}
			tam--;
			return item;
		}
	}
	return -1;
}

/*
* Resumen:
*	Recorre la lista desde el head hasta encontrar un 
*	nodo con el atributo info igual al item entregado.
* Input:
*	elem
*	item : Valor de info que se busca encontrar como
*	atributo en alguno de los nodos de la lista.
* Output:
*	bool
*	true : Se encontró el elemento.
*	false : No se encontró el elemento.
*/
bool lista::find(elem item)
{
	nodoLista* aux = head;
	while(aux->sig != nullptr)
	{
		if(aux->sig->info == item)
			return true;
		aux = aux->sig;
	}
	return false;
}

/*
* Resumen:
*	Entrega el tamaño de la lista.
* Input:
*	None.
* Output:
*	int
*	Entrega el valor de tam.
*/
int lista::size()
{ return tam; }

/*
* Resumen:
*	Entrega el valor del atributo info del nodo en la 
*	posición solicitada. Se considera el orden de los
*	nodos como 0-indexado. Se valida el indice dado.
* Input:
*	unsigned int
*	i : indice 
* Output:
*	elem
*	El valor del atributo info del nodo en la posición
*	dada.
*/
elem lista::getValue(unsigned int i)
{
	if(i<0 || i>=tam)
		return -1;

	nodoLista* aux = head;
	while(i--)
		aux = aux->sig;

	return aux->sig->info;
}

/*
* Resumen:
*	Escribe los nodos de la lista por el stream de salida
*	entregado. En caso de que se esté escribiendo por
*	stdout (terminal) se imprime con colores para
*	distinguir los nodos que están marcados como visitados.
*	Su uso es sólo para debuguear.
* Input:
*	std::ostream
*	&out referencia al stream de salida donde escribir todo.
* Output:
*	None.
*/
void lista::print(std::ostream& out)
{
	nodoLista* aux = head;
	
	if(visitado && out.rdbuf() == std::cout.rdbuf())
		out << "\033[32m";

	while(aux->sig != nullptr)
	{
		out << "[" << aux->sig->info << "]";
		if(aux->sig != tail)
			out << "->";

		aux = aux->sig;
	}

	if(visitado && out.rdbuf() == std::cout.rdbuf())
		out << "\033[0m";

	out << endl;
} 

/*
* Resumen:
*	Escribe los nodos de la lista por el stream de salida
*	entregado. Esta implementación es para una lista que
*	se esté usando para un digrafo, y por ende tambíen
*	imprime pesos. En caso de que se esté escribiendo por
*	stdout (terminal) se imprime con colores para 
*	distinguir los nodos que están marcados como visitados.
*	Su uso es sólo para debuguear.
* Input:
*	std::ostream
*	&out referencia al stream de salida donde escribir todo.
* Output:
*	None.
*/
void lista::printDigrafo(std::ostream& out)
{
	nodoLista* aux = head;
	
	if(visitado)
		out << "\033[32m";

	while(aux->sig != nullptr)
	{
		out << "[" << aux->sig->info << "]";
		if(aux->sig != tail)
			out << "-" << aux->sig->sig->peso << "->";

		aux = aux->sig;
	}
	if(visitado)
	    out << "\033[0m";

	out << endl;
}

/*
* Resumen:
*	Sea la lista enlazada simple de un nodo v,
*	se establece el peso del arco del digrafo
*	pesado (v,a) con un valor p. Se recorre la
*	lista del nodo v hasta encontrar su elemento 
*	con valor de info a. Si no lo encuentra no
*	hace nada. Si no existe el arco (v,a) no
*	cambia nada.
* Input:
*	elem
*	a : Nodo de destino del arco que es modificado.
*	int
*	p : Peso nuevo del arco.
* Output:
*	None.
*/
void lista::setPeso(elem a, int p)
{
	nodoLista* aux = head;
	while(aux->sig != nullptr)
	{
		if(aux->sig->info == a)
		{
			aux->sig->peso = p;
			return;
		}
		aux = aux->sig;
	}
	return;
}

/*
* Resumen:
*	Entrega el peso que tiene el arco que parte
*	desde el nodo del cual es esta lista (v) hasta 
*	el nodo entregado como parámetro (a).
* Input:
*	elem
*	a : Nodo de interés.
* Output:
*	int
*	Peso del arco (v,a)
*	-1 si no existe tal arco.
*/
int lista::getPeso(elem a)
{
	nodoLista* aux = head;
	while(aux->sig != nullptr)
	{
		if(aux->sig->info == a)
			return aux->sig->peso;

		aux = aux->sig;
	}
	return -1;
}

int lista::getPesoPos(int i){
    if(i<0 || i>=tam)
		return -1;

	nodoLista* aux = head;
	while(i--)
		aux = aux->sig;

	return aux->sig->peso;
}

/*
* Resumen:
*	Marca como visitado al nodo entregado (osea la lista
*	que representa todos los adyacentes del nodo).
*	Si ya está marcado como visitado no pasa nada.
* Input:
*	elem
*	a : Nodo al cual marcar como visitado.
* Output:
*	None.
*/
void lista::visitar()
{ visitado = true; }

/*
* Resumen:
*	Marca como no visitado al nodo entregado. (osea la lista
*	que representa todos los adyacentes del nodo). Si no está
*	marcado como visitado no pasa nada.
* Input:
*	elem
*	a : Nodo al cual marcar como no visitado.
* Output:
*	None.
*/
void lista::desvisitar()
{ visitado = false; }

/*
* Resumen:
*	Indica si el nodo entregado está marcado como visitado.
*	(osea la lista que representa todos los adyacentes del nodo)
* Input:
*	elem
*	a : Nodo al cual revisar.
* Output:
*	bool
*	true : Está marcado como visitado.
*	false : No está marcado como visitado.
*/
bool lista::estaVisitado()
{ return visitado; }

//=-=-=-COLA=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

/*
* Resumen:
*	Constructor de nodo de cola, inicializa la info como -1
*	y deja el sig apuntando a nullptr.
* Input:
*	None.
* Output:
*	None.
*/
nodoCola::nodoCola()
{
	sig = nullptr;
	info = -1;
}

/*
* Resumen:
*	Constructor de la cola, inicializa frente, fin y tam
* Input:
*	None
* Output:
*	None
*/
cola::cola()
{
	frente = fin = nullptr;
	tam = 0;
}

/*
* Resumen:
*	Destructor de la cola, llama a la función clear()
* Input:
*	None
* Output:
*	None
*/
cola::~cola()
{
	if(DEBUG>=1) std::cout << "\t\t\tantes ~cola";
	clear();
	if(DEBUG>=1) std::cout << "\t\t\tantes ~cola";
}

/*
* Resumen:
*	Añade un elem al final de la cola. El elem representa
*	un nodo del grafo.
* Input:
*	elem
*	a : Elemento a agregar a la cola.
* Output:
*	None
*/
void cola::encolar(elem a)
{
	if(tam == 0)
	{
		frente = new nodoCola;
		fin = frente;
		frente->info = a;
		frente->sig = nullptr;
	}
	else
	{
		nodoCola* temp = new nodoCola;
		temp->info = a;
		temp->sig = nullptr;
		fin->sig = temp;
		fin = temp;
	}
	tam++;
}

/*
* Resumen:
*	Saca un elem de la cola.
* Input:
*	None
* Output:
*	elem
*	Retorna el elem quitado.
*/
elem cola::desencolar()
{
	if(tam)
	{
		nodoCola* temp = frente;
		frente = frente->sig;
		elem t = temp->info;
		delete temp;
		tam--;
		return t;
	}
	return -1;
}

/*
* Resumen:
*	Devuelve el elem del frente de la cola.
*	Incluye una revisíon de si efectivamente
*	la cola contiene elementos.
* Input:
*	None.
* Output:
*	elem
*	-1 si la cola está vacía
*	info del elem en frente de la cola.
*/
elem cola::get()
{ return (!tam?-1:frente->info); }

/*
* Resumen:
*	Indica el tamaño de la cola.
* Input:
*	None.
* Output:
*	int: El tamaño de la cola.
*/
int cola::size()
{ return tam; }

/*
* Resumen:
*	Indica si está vacía o no la cola.
* Input:
*	None.
* Output:
*	bool
*	true : Está vacía.
*	false : No está vacía.
*/
bool cola::empty()
{ return tam == 0; }

/*
* Resumen:
*	Vacía la cola iterarivamente liberando la memoria
* Input:
*	None.
* Returns:
*	None.
*/
void cola::clear()
{
	nodoCola* temp = frente;
	nodoCola* aux;
	
	while(tam--)
	{
		aux = temp->sig;
		delete temp;
		temp = aux;
	}
	tam = 0;
}

//=-=-=-MIN HEAP=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

/*
* Resumen:
*	Constructor de nodo para el minHeap.
*	Todo en -1.
* Input:
*	None.
* Output:
*	None.
*/
nodoHeap::nodoHeap()
{
	nodo = -1;
	distancia = -1;
}

/*
* Resumen:
*	Define la comparación de nodos en base al atributo
*	de distancia, así queda la priorización en base a
*	este mismo. Un nodo es mayor que otro (tiene mayor
*	prioridad) si su distancia es menor.
* Input:
*	nodoHeap
*	&o referencia al otro nodoHeap con el que se compara.
* Output:
*	bool
*	true : el nodo lhs tiene menor distancia que el rhs (o).
*	false : el lhs tiene mayor o igual distancia que el 
*	rhs (o).
*/
bool nodoHeap::operator>(nodoHeap& o)
{ return distancia < o.distancia; }

/*
void nodoHeap::operator=(nodoHeap otro){
    nodo = otro.nodo;
    distancia = otro.distancia;
}
*/

/*
* Resumen:
*	Constructor de minHeap, crea el arreglo dinámico
*	con el tamaño entregado.
* Input:
*	int
*	n : Tamaño del arreglo dinámica.
* Output:
*	None.
*/
minHeap::minHeap(int n)
{
	arr = new nodoHeap[n+1];
	cantNodos = 0;
}

/*
* Resumen:
*	Libera el arreglo dinámico usado por el minHeap.
* Input:
*	None.
* Output:
*	None.
*/
minHeap::~minHeap()
{
	if(DEBUG>=1) std::cout << "\t\t\tantes ~minHeap";
	delete[] arr;
	if(DEBUG>=1) std::cout << "\t\t\tantes ~minHeap";
}

/*
* Resumen:
*	Agrega un elemento al minHeap, primero lo agrega
*	al final y luego se reajusta con el método flotar.
* Input:
*	elem
*	a : elem a agregar al minHeap.
*
*	int
*	d : Distancia del nodo a almacenar. En base a este
*	atributo se ordena el minHeap.
* Output:
*	None.
*/
void minHeap::insert(elem a, int d)
{
	arr[cantNodos+1].nodo = a;
	arr[cantNodos+1].distancia = d;
	flotar(cantNodos+1);
	cantNodos++;
}

/*
* Resumen:
*	Entrega el atributo elem del nodo con mayor PRIORIDAD,
* 	NO el con mayor valor de distancia.
* Input:
*	None.
* Output:
*	elem
*	Elemento con menor valor de distancia.
*/
elem minHeap::max()
{
	return arr[1].nodo;
}

/*
* Resumen:
*	Entrega el atributo elem del nodo con mayor PRIORIDAD,
* 	NO el con mayor valor de distancia. Luego lo elimina
*	del minHeap, sustituyendolo por el último nodo y luego
*	hundiendo recursivamente.
* Input:
*	None.
* Output:
*	elem
*	Elemento con menor valor de distancia.
*/
elem minHeap::eliminarMax()
{
	elem max = arr[1].nodo;
	
	arr[1] = arr[cantNodos];
	arr[cantNodos].nodo = -1;
	arr[cantNodos].distancia = -1;
    
	cantNodos--;
	hundir(1);
	
	
	return max;
}

/*
* Resumen:
*	Método recursivo para elevar a elementos que
*	no cumplen con tener menor prioridad que su
*	padre. 
* Input:
*	Indice del elemento considerado en esta llamada
*	recursiva.
* Output:
*	None.
*/
void minHeap::flotar(int a)
{
	if(a==1) return;
	if(arr[a] > arr[a/2])
	{
		nodoHeap temp = arr[a/2];
		arr[a/2] = arr[a];
		arr[a] = temp;
		flotar(a/2);
	}
}

/*
* Resumen:
*	Método recursivo para bajar en el 'árbol' a 
*	elementos que no cumplen con tener mayor prioridad
*	que sus hijos.
* Input:
*	Indice del elemento considerado en esta llamada
*	recursiva.
* Output:
*	None.
*/
void minHeap::hundir(int a)
{
	if(a*2 > cantNodos) return; // no se puede hundir más
	if(arr[a*2] > arr[a] || (arr[a*2+1] > arr[a] && arr[a*2+1].nodo != -1))
	{
		if(arr[a*2+1] > arr[a*2] && arr[a*2+1].nodo != -1)
		{
			nodoHeap temp = arr[a*2+1];
			arr[a*2+1] = arr[a];
			arr[a] = temp;
			hundir(a*2+1);
		}
		else
		{
			nodoHeap temp = arr[a*2];
			arr[a*2] = arr[a];
			arr[a] = temp;
			hundir(a*2);
		}
	}
}

/*
* Resumen:
*	Indica el tamaño del Heap.
* Input:
*	None.
* Output:
*	int: El tamaño del Heap.
*/
int minHeap::size()
{
    return cantNodos;
}

/*
* Resumen:
*	Escribe los nodos del min heap por el stream de salida
*	entregado. 
*	Su uso es sólo para debuguear.
* Input:
*	std::ostream
*	&out referencia al stream de salida donde escribir todo.
* Output:
*	None.
*/
void minHeap::print(std::ostream& out)
{
	for(int i = 1; i<cantNodos+1; i++)
		out << arr[i].nodo << " ";
	out << endl;
}
