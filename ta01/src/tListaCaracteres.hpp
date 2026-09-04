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
		int maxSize;
		int curr;

		bool resize();				/*_*/

	public:
		tListaCaracteres();			/*_*/
		tListaCaracteres(int);			/*_*/
		tListaCaracteres(const char*, int);	/*_*/
		~tListaCaracteres();			/*_*/

		bool moveToPos(int);			/*_*/
		void moveToStart();			/*_*/
		void moveToEnd();			/*_*/
		void movePrev();			/* */
		void moveNext();                        /* */

		char get() const;			/* */
		void set(const char);			/* */
		bool insert(const char);		/* */
		bool erase();				/* */

		void append(const char);		/* */
		void concat(const std::string&);	/* */
		
		void clear();				/* */

		int getSize();				/*_*/
		int getCapacity();			/*_*/
};

struct tNodoLinea
{
	struct tNodoLinea* next;
	int linNum;
	tListaCaracteres info;
};

#endif
