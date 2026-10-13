#ifndef TPILA_HPP
#define TPILA_HPP

#include "Tipos.hpp"

struct tNodoPila{
    Carta dato;
    tNodoPila* sig;

    tNodoPila(const Carta& C);
};

class tPila { /* Mazo y Descarte (LIFO , lista enlazada) */
    public:
    tPila();
    ~tPila();

    void push(const Carta &dato);
    Carta pop(); /* pre: !vacia () */
    Carta topValue () const; /* pre: !vacia() */

    bool vacia() const;
    int tamanio () const;
    void clear();

    private:
    int tam;
    tNodoPila *tope;
    
};

#endif
