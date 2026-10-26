#ifndef JUEGO_HPP
#define JUEGO_HPP

#include "Pila.hpp"
#include "Cola.hpp"
#include "ABB.hpp"
#include "AVL.hpp"

#define MAX_MANO 5
#define MAX_VIDA 30
#define MAX_ENERGIA 3
#define DMG 4

int minimo(int, int);
int maximo(int, int);

//									MANO
void robar(tPila*, tPila*, Carta*, int*, bool);				/*x*/
void jugar(tCola*, tPila*, Carta*, int*, int*, int*, int, bool*, bool);	/*x*/
void descartar(tPila*, Carta*, int*, int, bool);			/*x*/
void atacar(tCola*, int*, int*, int*, bool*, bool*);			/*x*/
void imprimirMano(const Carta*, int);					/*x*/

//									HORDA
void imprimirHorda(tCola*);						/*x*/

//									BESTIARIO
void imprimirBestiario(const tABB*);					/*x*/

//									GRIMORIO
void imprimirAVL(const tAVL*);						/*x*/
void guardar(const tAVL*, const std::string*);				/*x*/

#endif
