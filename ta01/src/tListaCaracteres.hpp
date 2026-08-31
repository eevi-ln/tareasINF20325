#ifndef T_LISTA_CARACTERES_HPP
#define T_LISTA_CARACTERES_HPP

class tListaCaracteres
{
	private:
		char* listArray;
		size_t listSize;
		size_t maxSize;
		size_t curr;

		bool resize();		// llamado interanmente, duplica tamaño

	public:
		tListaCaracteres(int);	// constructor con capacidad inicial dada
		~tListaCaracteres();

		bool insert(int, char);
		char erase(int, char);

		void concat(const char*, size_t);
		
		void clear();
};

struct tNodoLinea
{
	struct tNodoLinea* sig;
	int nro_linea_parrafo;
	tListaCaracteres info;
};

#endif
