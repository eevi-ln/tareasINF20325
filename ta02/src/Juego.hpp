#ifndef JUEGO_HPP
#define JUEGO_HPP

#include "Pila.hpp"
#include "Cola.hpp"

#define MAX_MANO 5
#define MAX_VIDA 30
#define MAX_ENERGIA 3

int minimo(int, int);
int maximo(int, int);

//								MANO
void robar(tPila*, tPila*, Carta*, int*);			/*x*/
void jugar(tCola*, tPila*, Carta*, int*, int*, int*, int);	/*x*/
void descartar(tPila*, Carta*, int*, int);			/*x*/
void atacar(tCola*, Carta*, int*, int*, int*);			/*x*/
void imprimirMano(Carta*, int*);				/*x*/

//								HORDA
void imprimirHorda(tCola*);					/*x*/

//								BESTIARIO
void imprimirBestiario(const tABB*);				/*x*/

//								GUARDAR
void guardar();							/*x*/

#endif
