#ifndef ABB_HPP
#define ABB_HPP

#include "Tipos.hpp"
#include <iostream>

struct tNodoABB{
    int id;
    Enemigo e;
    tNodoABB* izq;
    tNodoABB* der;
};

class tABB { /* Bestiario (por ID) */
    public:
    tABB();
    ~tABB();

    bool insertar(const Enemigo &dato); /* clave = dato.id; false si ya existia */
    bool buscar(int id, Enemigo* out) const;

    bool vacio() const; /* true si numNodos == 0 */
    
    int tamanio () const;

    void inOrden(std::ostream &salida) const; /* usa operator << de Enemigo */
    void inOrdenHelp(tNodoABB* n, std::ostream &salida) const;

    void clear(); /* recursivo en post -orden (arboles <= 1000 nodos) */
    void clearHelp(tNodoABB* n);

    private:

    
    tNodoABB *raiz;
    int numNodos;
};

#endif
