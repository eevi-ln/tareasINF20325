#ifndef ESTRUCTURASAUXILIARES_HPP
#define ESTRUCTURASAUXILIARES_HPP

typedef int elem;

#define no 0
#define si 1

struct nodoLista{
    elem info;
    nodoLista* sig;

    nodoLista();
};

class lista {
private:
    nodoLista* head;
    nodoLista* tail;
    unsigned int tam;
    bool visitado;
public:
    lista();
    ~lista();
    void clear();
    
    int append(elem item);
    elem erase(elem);
    bool find(elem);

    int size();

    elem getValue(unsigned int);
    void print();

    void visitar();
    void desvisitar();
    bool estaVisitado();
};

struct nodoCola{
    elem info;
    nodoCola* sig;

    nodoCola();
};

class cola{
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
#endif