#ifndef AVL_HPP
#define AVL_HPP

#include "Tipos.hpp"

struct tNodoAVL{
    int id;
    Carta c;
    int altura;
    tNodoAVL* izq;
    tNodoAVL* der;
};

class tAVL { /* Grimorio (balanceo estricto) */
    public:
    tAVL();
    ~tAVL();

    bool insertar(const Carta &c); /* false si la clave ya existia */
    bool buscar(int id, Carta* out) const;

    void guardarRecorridos(std::ostream &salida) const; /* pre -orden , salto , in-orden */

    void clear();
    void clearHelp(tNodoAVL* n);
    
    void print();
    void printHelp(tNodoAVL* n, int nivel);

    private:
    tNodoAVL* raiz;
    int numNodos;
    bool balanceado;

    int altura(tNodoAVL *n) const;
    int factorBalance(tNodoAVL *n) const;

    void actualizarAlturas(tNodoAVL* inicio, tNodoAVL* fin);
    void balancear(tNodoAVL* inicio, tNodoAVL* fin);
    
    tNodoAVL* rotDer(tNodoAVL *n); /* LL: simple a la derecha */
    tNodoAVL* rotIzq(tNodoAVL *n); /* RR: simple a la izquierda */
    tNodoAVL* rotIzqDer(tNodoAVL *n); /* LR: doble izquierda -derecha */
    tNodoAVL* rotDerIzq(tNodoAVL *n); /* RL: doble derecha -izquierda */
};

#endif
