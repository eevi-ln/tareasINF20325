#ifndef T_PARRAFO_HPP
#define T_PARRAFO_HPP

#include "tListaCaracteres.hpp"

//lista enlazada simple
class tParrafo
{
	private:
		tNodoLinea* headLinea;			
		tNodoLinea* tailLinea;
		tNodoLinea* curr;

		int pos;
		int cantLineas;

	public:
		tParrafo();					/*_*/

		void moveToStart();				/*_*/
		void moveToNext();				/*_*/

		tNodoLinea* get() const;			/*_*/
		tNodoLinea* getHead() const;			/*_*/
		tNodoLinea* getLine(int) const;			/* */
		void append(const tListaCaracteres&);		/*_*/

		void reflowPush(tNodoLinea*);			/*_*/
		void reflowPull(tNodoLinea*);			/*_*/
		void fusionarLineas(int, int);			/*_*/

};

struct tNodoParrafo
{
	struct tNodoParrafo* prev;
	struct tNodoParrafo* next;
	int idParrafo;
	tParrafo info;
};

void inicializarParrafo(tParrafo &parrafo , int idParrafo);	/*_*/

#endif
