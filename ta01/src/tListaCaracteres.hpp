#ifndef T_LISTA_CARACTERES_HPP
#define T_LISTA_CARACTERES_HPP

#define DEFAULT_CAPACITY 1

#include <string>

//lista en base a arreglos
class tListaCaracteres
{
	private:
		char* listArray;
		size_t listSize;
		size_t maxSize;
		size_t curr;

		bool resize();				/*x*/

	public:
		tListaCaracteres();			/* */
		tListaCaracteres(size_t);		/* */
		~tListaCaracteres();			/* */

		bool moveToPos(size_t);			/* */
		void moveToStart();			/* */
		void moveToEnd();			/* */
		char get() const;			/* */
		size_t getsize();

		bool insert(const char);		/* */
		bool erase();				/* */

		void append(const char);		/* */
		void concat(const std::string&);	/* */
		
		void clear();				/* */
};

struct tNodoLinea
{
	struct tNodoLinea* next;
	int parNum;
	tListaCaracteres info;
};

#endif
