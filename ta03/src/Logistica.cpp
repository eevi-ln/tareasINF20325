#include <iostream>
#include "Digrafo.hpp"
#include "Grafo.hpp"
#include "Logistica.hpp"

/*
* Resumen:
*	Encuentra los nodos que están a una distancia
*	mínima de exáctamente dos arcos.
*	Solo llama a sugerirHelp, este se encarga de la
*	lógica de buscar los nodos que cumplen con la
* 	condición. 
* Input:
*	grafo
*	&g : grafo sobre el cual aplicar la función.
*	
*	elem
*	a : Centro en el cual partir. Sobre este se
*	buscan los nodos que tienen distancia de dos 
*	arcos.
* Output:
*	lista*
*	Puntero a la lista que contiene los nodos
*	que cumplen con el criterio.
*/
lista* sugerir(grafo& g, elem a)
{ return g.sugerirHelp(a); }

/*
* Resumen:
*	Encuentra y retorna el nodo con el mayor
*	grado.
* Input:
*	grafo
*	&g : grafo sobre el cual aplicar la función.
* Output:
*	elem
*	Nodo el cual tiene el grado mayor.
*/
elem hub(grafo& g)
{
	int max;
	elem maxNodo;
	for(elem i = 0; i<g.numeroNodos(); i++)
	{
		if(i == 0)
		{
			maxNodo = i;
			max = g.grado(i);
		}
		else
		{
			if(max < g.grado(i))
			{
				maxNodo = i;
				max = g.grado(i);
			}
		}
	}
	return maxNodo;
}

/*
* Resumen:
*	Entrega la cantidad de componentes conexos
*	que tiene el grafo dado. Para esto se hace
*	recorrido a lo ancho a partir de cada nodo
*	que no ha sido visitado antes, contando cada
*	vez que se hace una busqueda nueva.
* Input:
*	grafo
*	&g : grafo sobre el cual aplicar la función.
* Output:
*	int
*	Número de zonas conexas.
*/
int zonas(grafo& g)
{
	int zonas = 0;
	for(int i = 0; i<g.numeroNodos(); i++)
	{
		//cout << "nodo " << i << endl;
		if(!g.estaVisitado(i))
		{
			//cout << "no visitado" << endl;
			zonas++;
			elem* l = g.ancho(i);
			delete[] l;
		}
	}
	return zonas;
}

/*
* Resumen:
*	Entrega la cantidad total de nodos
*	alcanzables en en uno o dos arcos.
*	El grado del nodo nos dice cuantos
*	están a un salto, mientras que la lista
*	de nodos a dos saltos nos la da la
*	función sugerir.
* Input:
*	grafo
*	&g : grafo sobre el cual aplicar la función.
*
*	elem
*	a : nodo de interés sobre el cual calcular
* Output:
*	int
*	cantidad de centros alcanzables desde
*	el nodo a con dos saltos como máximo.
*/
int cobertura(grafo& g, elem a)
{
	lista* L = sugerir(g,a);
	int s = L->size();
	delete L;
	return s + g.grado(a);
}

/*
* Resumen:
*	Encuentra todos los nodos que al ser removidos
*	separan el grafo en una mayor cantidad de componentes
*	conexas. Para esto calcula cuantas zonas tiene
*	inicialmente el grafo (componentes conexas) y luego
*	revisa si esta cantidad aumenta al quitar cada nodo.
* Input:
*	grafo
*	&g : grafo sobre el cual aplicar la función.
* Output:
*	lista*
*	Puntero a la lista generada que contiene los nodos
*	que cumplen con la condición.
*/
lista* criticos(grafo& g)
{
	g.desvisitarTodo();
	int zonasActual = zonas(g);
	lista* L = new lista;
	g.desvisitarTodo();
	
	for(int i = 0; i<g.numeroNodos(); i++)
	{
		g.visitar(i);
		if(zonas(g) > zonasActual)
			L->append(i);
		g.desvisitarTodo();
	}
	return L;
}

/*
* Resumen:
*
* Input:
*
* Output:
*
*/


lista* ruta(digrafo& g, elem origen, elem destino, int* costo)
{
    g.desvisitarTodo();
    int n = g.numeroNodos();
	minHeap m((n*(n+1)/2)+1);
    int* D = new int[n];
    elem* padres = new elem[n];

    lista* camino = new lista;

    for(int i = 0; i<n; i++){
        if(i != origen){
            D[i] = -1;
        }else{
            D[i] = 0;
        }
    }
    //cout << "prueba 1" << endl;

    m.insert(origen, 0);

    //cout << "prueba 2" << endl;
    bool flag = false;

    while(m.size() && !flag){
        //m.print(cout);
        elem menor = m.eliminarMax();

        if(g.estaVisitado(menor)){
            continue;
        }
        g.visitar(menor);
        //cout <<  "__________menor: " << menor << endl;

        for(int i = 1; i<g.conexiones(menor)->size(); i++){
            //cout << "prueba 3" << endl;

            elem u = g.conexiones(menor)->getValue(i);
            if(g.peso(menor, u) + D[menor] < D[u] || D[u] == -1){
                D[u] = g.peso(menor, u) + D[menor];
                m.insert(u, D[u]);
                padres[u] = menor;

                if(u == destino){
                    flag = true;
                }
            }
            //cout << "prueba 4" << endl;
        }
        //cout << "prueba 5" << endl;
    }
    
    *costo = D[destino];

    if(flag){
        elem u = destino;
        elem* caminoInv = new elem[n];
        int c = 0;
        while(u != origen){
            caminoInv[c] = u;
            u = padres[u];
            c++;
        }
        caminoInv[c] = u;

        for(int i = c; i>-1; i--){
            camino->append(caminoInv[i]);
        }

        delete[] caminoInv;
    }
    delete[] D;
    delete[] padres;
    return camino;
}



/*
* Resumen:
*	Entrega una lista con los nodos que tienen
*	una mayor suma de pesos entrantes que salientes.
*	Para lograr esto se crea un arreglo arr con tamaño
*	igual a la cantidad de nodos. Luego se recorre
*	la lista de todos los arcos vecinos de cada nodo, 
*	para cada arco (v,u) de peso p se hacen dos operaciones
*	en el arreglo arr:
*	arr[v] -= p & arr[u] +=p
-	luego entonces quedarán con peso total positivo 
*	los que tienen mayor peso entrante que saliente.
* Input:
*	digrafo
*	&g : digrafo sobre el cual aplicar la función.
* Output:
*	lista*
*	puntero a la lista generada que contiene
*	los nodos que cumplen con la condición.
*/
lista* congestion(digrafo& g)
{
	int* a = new int[g.numeroNodos()];
	
	for(int i = 0; i<g.numeroNodos(); i++)
		a[i] = 0;
	
	for(int i = 0; i<g.numeroNodos(); i++)
	{
		for(int j = 1; j<(g.conexiones(i))->size(); j++)
		{
			//(g.conexiones(i))->printDigrafo();
			//cout << "peso a sumar: " << (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j)) << endl;
			
			a[i] -= (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j));
			a[(g.conexiones(i))->getValue(j)] += (g.conexiones(i))->getPeso(g.conexiones(i)->getValue(j));
			
			/*
			for(int i = 0; i<g.numeroNodos(); i++){
			    cout << a[i] << " ";
			}
			cout << endl;
			*/
		}
	}
	
	lista* L = new lista;
	for(int i = 0; i<g.numeroNodos(); i++)
	{
		if(a[i] > 0)
			L->append(i);
	}
	
	delete[] a;
	return L;
}
