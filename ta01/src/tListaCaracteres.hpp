#ifndef T_LISTA_CARACTERES_HPP
#define T_LISTA_CARACTERES_HPP

class tListaCaracteres
{
	private:
		char* listArray;
		int listSize;
		int maxSize;
		int curr;
		int resize();

	public:
		
};

struct tNodoLinea
{
	struct tNodoLinea* sig;
	int nro_linea_parrafo;
	tListaCaracteres info;
};

#endif
