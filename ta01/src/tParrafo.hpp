#ifndef T_PARRAFO_HPP
#define T_PARRAFO_HPP

#include "tListaCaracteres.hpp"

//lista enlazada simple
class tParrafo
{
	private:
		tNodoLinea* headLinea;			
		tNodoLinea* tailLinea;
		int cantLineas;

	public:
		tParrafo();

		void append(const tListaCaracteres&);
		void fuse(int, int);

		void reflowInsert(tNodoLinea*);
		void reflowErase(tNodoLinea*);

		void clear();
};

struct tNodoParrafo
{
	struct tNodoParrafo* ant;
	struct tNodoParrafo* sig;
	int id_parrafo;
	tParrafo info;
};

void inicializarParrafo(tParrafo &parrafo , int idParrafo);
void agregarLineaAlFinal(tParrafo &parrafo , const tListaCaracteres &linea);
void fusionarLineas(tParrafo &parrafo, int nroL1, int nroL2);
void reflowInsertar(tParrafo &parrafo , tNodoLinea* nodoActual);
void reflowBorrar(tParrafo &parrafo , tNodoLinea* nodoActual);
void liberarParrafo(tParrafo &parrafo);

#endif
