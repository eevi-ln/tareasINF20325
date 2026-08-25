#ifndef T_PARRAFO_HPP
#define T_PARRAFO_HPP

#include "tListaCaracteres.hpp"

class tParrafo
{
	private:
		tNodoLinea* headLinea;
		tNodoLinea* tailLinea;
		int cantLineas;

	public:
};

struct tNodoParrafo
{
	struct tNodoParrafo* ant;
	struct tNodoParrafo* sig;
	int id_parrafo;
	tParrafo info;
};

#endif
