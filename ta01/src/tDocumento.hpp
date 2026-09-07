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

		int cantParrafos;
		
	public:
		tDocumento();					/*_*/
		~tDocumento();					/*_*/

		void moveToPos(int);				/*_*/
		int getCantParrafos();				/*_*/

		tNodoParrafo* get() const;			/*_*/
		tNodoParrafo* getHead() const;			/*_*/
		tNodoParrafo* getOrCreatePar(int);		/*_*/

		void inicializarParrafo(tParrafo&, int);	/*_*/

		void print();					/*_*/
};

#endif
