#ifndef T_LISTA_CARACTERES_HPP
#define T_LISTA_CARACTERES_HPP

#define DEFAULT_CAPACITY 1

#include <string>

//lista en base a arreglos
class tListaCaracteres
{
	private:
		char* listArray;
		int listSize;
		int  maxSize;
		int  curr;

		bool resize();				/*x*/

	public:
		tListaCaracteres();			/* */
		tListaCaracteres(int);			/* */
		tListaCaracteres(const char*, int);	/*x*/
		~tListaCaracteres();			/* */

		bool moveToPos(int);			/* */
		void moveToStart();			/* */
		void moveToEnd();			/* */
		char get() const;			/* */
		int getsize();

		bool insert(const char);		/* */
		bool erase();				/* */

		void append(const char);		/* */
		void concat(const std::string&);	/* */
		
		void clear();				/* */
};

struct tNodoLinea
{
	struct tNodoLinea* next;
	int linNum;
	tListaCaracteres info;
};

#endif
