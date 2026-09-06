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

		void moveToStart();			/*_*/
		void moveToNext();			/*_*/
		void moveToPos(int);
		int getCantParrafos();

		tNodoParrafo* get() const;		/*_*/
		tNodoParrafo* getHead() const;		/*_*/
		tNodoParrafo* getOrCreatePar(int);	/*_*/

		void inicializarParrafo(tParrafo&, int);

		void print();

		void clear();
};

#endif
