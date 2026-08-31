#ifndef T_DOCUMENTO_HPP
#define T_DOCUMENTO_HPP

#include "tParrafo.hpp"

class tDocumento
{
	private:
		tNodoParrafo* head;
		tNodoParrafo* tail;
		int totalParrafos;
		
	public:
		tDocumento();
		tNodoParrafo* getOrCreatePar(int);
		void clear();
};

#endif
