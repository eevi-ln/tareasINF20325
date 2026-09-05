#ifndef T_DOCUMENTO_HPP
#define T_DOCUMENTO_HPP

#include "tParrafo.hpp"

//lista doblemente enlazada
class tDocumento
{
	private:
		tNodoParrafo* head;
		tNodoParrafo* tail;
		tNodoParrafo* curr;

		int pos;
		int cantParrafos;
		
	public:
		tDocumento();				/* */

		tNodoParrafo* getOrCreatePar(int);	/* */

		void clear();
};

#endif
