#ifndef GRAFO_HPP
#define GRAFO_HPP

#include "EstructurasAuxiliares.hpp"

class grafo{
    private:

    int cantNodos;
    int cantArcos;
    lista* Nodos;
    public:

    grafo(int n);
    ~grafo();

    int numeroNodos();
    int numeroArcos();

    void insertarArco(elem, elem);
    void eliminarArco(elem, elem);

    void print();

    bool arco(elem, elem);
    int grado(elem);

    void visitar(elem);
    void desvisitar(elem);
    bool estaVisitado(elem);
    void desvisitarTodo();

    elem* profundidad(elem);
    elem* ancho(elem);

    elem* sugerir_rutas_alternativas(int id_centro);
    elem centro_mas_conectado();
    int contar_zonas_logisticas();
    int calcular_cobertura(int id_centro);
    elem* centros_criticos();
};


#endif