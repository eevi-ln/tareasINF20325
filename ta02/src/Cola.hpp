#ifndef COLA_HPP
#define COLA_HPP

#include "Tipos.hpp"

struct tNodoCola{
    Enemigo dato;
    tNodoCola* sig;

    tNodoCola(const Enemigo&);
};


class tCola { /* Horda de enemigos (FIFO , lista enlazada) */
    public:

    tCola();
    ~tCola();

    void encolar(const Enemigo &dato);
    Enemigo desencolar (); /* pre: !vacia() */

    Enemigo frenteValue () const;/* pre: !vacia (); copia */
    Enemigo& frenteRef (); /* pre: !vacia(); permite modificar el frente */

    bool vacia() const;
    int tamanio () const;
    void clear();

    private:

    tNodoCola *frente;
    tNodoCola *fin;
    int tam;
};

#endif
