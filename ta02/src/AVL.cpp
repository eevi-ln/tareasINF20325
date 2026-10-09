#include "AVL.hpp"
#include <iostream>

tAVL::tAVL();
tAVL::~tAVL();
bool tAVL::insertar(const Carta &c);
bool tAVL::buscar(int id, Carta &out) const;

void tAVL::guardarRecorridos(ostream &salida) const;

void tAVL::clear();



int tAVL::altura(tNodoAVL *n) const;
int tAVL::factorBalance(tNodoAVL *n) const;

tNodoAVL* tAVL::rotDer(tNodoAVL *n); 
tNodoAVL* tAVL::rotIzq(tNodoAVL *n);
tNodoAVL* tAVL::rotIzqDer(tNodoAVL *n);
tNodoAVL* tAVL::rotDerIzq(tNodoAVL *n);