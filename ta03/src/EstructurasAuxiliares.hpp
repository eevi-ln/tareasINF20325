#ifndef ESTRUCTURASAUXILIARES_HPP
#define ESTRUCTURASAUXILIARES_HPP

#define DEBUG 1

#include <iostream>

using namespace std;

typedef int elem;

//=-=-=-LISTA ENLAZADA=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

struct nodoLista
{
	elem info;
	nodoLista* sig;
	int peso;
	nodoLista();
};

class lista
{
	private:
	nodoLista* head;
	nodoLista* tail;
	unsigned int tam;
	bool visitado;

	public:
	lista();
	~lista();
	void clear();
	
	void append(elem);
	void append(elem, int);
	elem erase(elem);
	bool find(elem);
	
	int size();
	
	elem getValue(unsigned int);
	void print(std::ostream&);
	void printDigrafo(std::ostream&);
	
	void setPeso(elem, int);
	int getPeso(elem);
    int getPesoPos(int);
	
	void visitar();
	void desvisitar();
	bool estaVisitado();
};

//=-=-=-COLA=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

struct nodoCola
{
	elem info;
	nodoCola* sig;
	
	nodoCola();
};

class cola
{
	private:
	nodoCola* frente;
	nodoCola* fin;
	int tam;
	
	public:
	cola();
	~cola();
	
	void encolar(elem);
	elem desencolar();
	elem get();
	int size();
	
	bool empty();
	void clear();
};

//=-=-=-MIN HEAP=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//

struct nodoHeap
{
	elem nodo;
	int distancia;
	
	nodoHeap();
	//void operator=(nodoHeap);

	bool operator>(nodoHeap&);
};


class minHeap
{
	private:
	nodoHeap* arr;
	int cantNodos;
	
	public:
	minHeap(int);
	~minHeap();
	
	void insert(elem, int);
	elem max();
	elem eliminarMax();
	
	void flotar(int);
	void hundir(int);
    int size();
	
	void print(std::ostream&);
	void clear();
};
#endif
