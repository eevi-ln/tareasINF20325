#ifndef DIGRAFO_HPP
#define DIGRAFO_HPP

#include "EstructurasAuxiliares.hpp"

class digrafo{
    private:

    int cantNodos;
    int cantArcos;
    lista* Nodos;
    public:

    digrafo(int n);
    ~digrafo();

    int numeroNodos();
    int numeroArcos();

    void insertarArco(elem, elem, int);
    void eliminarArco(elem, elem);

    void print(std::ostream&);

    bool arco(elem, elem);
    int grado(elem);
    int peso(elem, elem);

    void visitar(elem);
    void desvisitar(elem);
    bool estaVisitado(elem);
    void desvisitarTodo();

    elem* profundidad(elem);
    elem* ancho(elem);

    lista* conexiones(elem);

    
};


#endif
