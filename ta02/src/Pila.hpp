#ifndef TPILA_HPP
#define TPILA_HPP

struct tNodoPila{
    Carta dato;
    tNodoPila* sig;
};

tNodoPila::tNodoPila(const Carta&);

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
    tNodoPila *tope;
    int tam;
};

#endif
