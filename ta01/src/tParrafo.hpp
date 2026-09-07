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
		tParrafo();					/*_*/
		~tParrafo();

		tNodoLinea* getHead() const;			/*_*/
		tNodoLinea* getLine(int) const;			/* */
		void append(const tListaCaracteres*);		/*_*/

		void reflowPush(tNodoLinea*);			/*_*/
		void reflowPull(tNodoLinea*);			/*_*/
		void fusionarLineas(int, int);			/*_*/

		int getCantLineas();
		void print();

		tParrafo& operator=(const tParrafo& otra);
};

struct tNodoParrafo
{
	struct tNodoParrafo* prev;
	struct tNodoParrafo* next;
	int idParrafo;
	tParrafo info;
};

#endif
