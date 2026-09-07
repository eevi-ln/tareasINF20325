#ifndef T_LISTA_CARACTERES_HPP
#define T_LISTA_CARACTERES_HPP

#define DEFAULT_CAPACITY 1

#include <string>
#include <iostream>
using namespace std;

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
		void movePrev();			/*_*/
		void moveNext();                        /*_*/

		char get() const;			/*_*/
		void set(char);				/*_*/
		bool insert(char);			/*_*/
		char erase();				/*_*/

		bool append(const char);		/*_*/
		void concat(const char*, int);		/*_*/
		
		void clear();				/*_*/

		char at(int) const;			/*_*/
		int getSize();				/*_*/
		int getCapacity();			/*_*/

		std::string asString();			/*_*/

		void print();

		tListaCaracteres& operator=(const tListaCaracteres& otra);
};

struct tNodoLinea
{
	struct tNodoLinea* next;
	int linNum;
	tListaCaracteres info;
};



#endif
