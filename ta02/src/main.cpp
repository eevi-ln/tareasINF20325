#include "Juego.hpp"

const unsigned char DEBUG = 0;

/* 
* Resumen:
*	Función shortcut para avisar errores sin repetir 
*       de manera tediosa el cout en el código.
*
* Input:
*	int
*	linea : número de la línea en la que ocurrió el error.
*
* Output:
*	false : siempre retorna false, corta la carga del
*	archivo inicio.txt
*/
bool error(int linea)
{
	std::cout << '[' << linea << "] ERROR\n";
	return false;
}

const std::string HEADERS[] 	= { "ID|NOMBRE|COSTE|ATAQUE|EFECTO",
				    "ID|NOMBRE|VIDA|ATAQUE",
				    "ID",
				    "ID"};

/*
* Resumen:
* 	Dado un puntero de string lo convierte a mayúsculas
* 	se utiliza para en la revisión de coincidencia de 
* 	comandos dado que estos son insensibles a mayúsculas.
* Input:
* 	std::string*
* 	s : puntero al string que es convertido a mayúsculas.
*
* Output:
* 	None.
*/
void toMayus(std::string* s)
{
	for(size_t i = 0; i < s->length(); i++)
		s->at(i) -= ((s->at(i) >= 'a' && s->at(i) <= 'z') ? ('a'-'A') : 0);
}

/*
* Resumen:
* 	Dado un puntero a string cuenta la cantidad de 
* 	apariencias de un char en él.
* Input:
* 	std::string*
* 	s : puntero al string en el que se cuentan las
* 	apariencias.
*
* 	char
* 	c : caracter que será contado
* Output:
* 	size_t : cantidad de apariencias del char en el
* 	string.
*/
size_t count(const std::string* s, char c)
{
	size_t result = 0;
	for(size_t i = 0; i < s->length(); i++) 
		if(s->at(i) == c) result++;

	return result;
}

/*
* Resumen:
*	Trunca los espacios al comienzo y el final de cada
*	columna de un string dado.
* Input:
* 	std::string*
* 	s : Puntero al string que es truncado.
* Output:
*	None.
*/
void truncarEspacios(std::string* s)
{
	std::string result;
	std::string temp;

	short l{0}, r{0};
	while(l != -1 && r != -1)
	{
		r = s->find('|', l+1);

		if(l != -1)
			temp = s->substr(l+(l == 0 ? 0 : 1), r-l-1+(l == 0 ? 1 : 0));

		l = r;
		while(temp[temp.length()-1] == ' ') temp.pop_back();
		int end = temp.find_first_not_of(" \t", 0);
		if(end != -1)
			temp = temp.substr(end);
		result += temp+'|';
	}
	if((*s)[s->length()-1] != '|') result.pop_back();

	*s = result;
	return;

}

//void truncarEspaciosIndividual(std::string* s)
//{
//	while(!s->empty() && s->at(s->length()-1) == ' ') s->pop_back();
//	size_t i = s->find_first_not_of(' ');
//	for(size_t j = 0; i+j < s->length(); j++)
//		(*s)[j] = (*s)[i+j];
//
//	while(i--) s->pop_back();
//}

/*
* Resumen:
*	Revisa si un string dado es un número. Utilizado antes
*	de intentar convertir a número con std::strtol y para
*	saber si se entregó un argumento del tipo esperado.
*	La función falla si se entrega un número negativo,
*	pues el "-" mata la verificación, pero da lo mismo ya
*	que de por si no hay ninguna ocasión en la que se 
*	reciban números negativos en la tarea.
* Input:
* 	std::string*
* 	s : puntero al string que es revisado.
* Output:
*	true : el string dado es un número.
*	false : el string no es un número.
*/
bool isNumeric(const std::string* s)
{
	for(size_t i = 0; i < s->length(); i++) 
		if(!(s->at(i) >= '0' && s->at(i) <= '9') || (s->at(0) == '0' && s->length() != 1))
			return false;

	return true;
}

/*
* Resumen:
*	Lee un número en el contexto de lectura de un archivo
*	inicio.txt. Revisa que sea número (ver isNumeric),
*	luego revisa que esté dentro del rango esperado
*	entregado. Avanza los cursores limitantes de la columna
*	revisada al próximo para de "|" para facilitar la
*	revisión de la línea.
* Input:
* 	std::string*
* 	s : puntero de la línea que es revisada, contiene "|"
* 	que limitan las columnas donde se está leyendo los
* 	números.
* 	int*
* 	l : posición donde inica la columna en la línea dada.
* 	r : posición donde termina la columna en la línea dada.
*	Estos son entregados como punteros para ser editados y
*	facilitar la lectura de la próxima columna (ver
*	funciones de procesarX más adelante)
*	int
*	minim : mínimo número permitido para la variable que
*	se está leyendo.
*	maxim: máximo número permitido para la variable que
*	se está leyendo.
* Output:
*	
*/
int leerNum(const std::string* s, int* l, int* r, int minim, int maxim, bool* interrupt)
{	
	long num;
	*r = s->find('|', *l);

	if(DEBUG >= 2)
	{
		std::cout << *s << '\n';
		for(int i = 0; i < *l; i++) std::cout << ' ';
		std::cout << '[';
		for(int i = *l; i < *r -1; i++) std::cout << ' ';
		std::cout << ")\n";
		std::cout << "l: " << *l << " , r: " << *r << '\n';
	}

	if(*r == (*l)){ *interrupt = true; return -1; }
	// Error de columna vacía

	std::string col = s->substr(*l, *r - *l);
	if(!isNumeric(&col)){ *interrupt = true; return -1; }
	// Error de entregar texto en lugar de numero

	num = std::strtol(col.data(), nullptr, 10);

	if(!(num >= minim && num <= maxim)){ *interrupt = true; return -1; }
	/* ID fuera de los límites dados. strtol se encarga de que 
	   el overflow o underflow de los 32 bits del long no tenga
	   efectos raros como que el número se interprete dentro del 
	   rango [1, 9999].					     */

	*l = (*r)+1;

	return (int)num;
}

int leerArgumentos(const std::string* line, std::string* comando, std::string* argumento)
{
	short argNum = 0;

	short l = 0;
	short r = line->find_first_of(" \t", l);
	*comando = line->substr(l, r-l);

	std::string temp;

	l = line->find_first_not_of(" \t", r);

	if(l != -1)
	{
		argNum = 1;
		r = line->find_first_of(" \t", l+1);
		*argumento = line->substr(l, r-l);

		if(r != -1)
		{
			argNum = 2;
			temp = line->substr(r);

		}
	}

	return argNum;
}

short transformar(const std::string* s)
{
	if(*s == "@GRIMORIO") 			return 0;
	else if(*s == "@BESTIARIO") 		return 1;
	else if(*s == "@MAZO") 			return 2;
	else if(*s == "@HORDA") 		return 3;
	return -1;
}

short argCount(const std::string* s)
{
	if(*s == "ROBAR") 			return 0;
	else if(*s == "JUGAR") 			return 1;
	else if(*s == "DESCARTAR") 		return 1;
	else if(*s == "ATACAR") 		return 0;
	else if(*s == "IMPRIMIR_MANO") 		return 0;
	else if(*s == "IMPRIMIR_HORDA") 	return 0;
	else if(*s == "IMPRIMIR_BESTIARIO") 	return 0;
	else if(*s == "IMPRIMIR_AVL") 		return 0;
	else if(*s == "GUARDAR")		return 1;
	return -1;
}

void procesarGrimorio(const std::string* s, tAVL* grimorio, bool* interrupt)
{
	Carta c;
	std::string col;
	int num;

	// 								ID
	int l{0}, r{0};
	num = leerNum(s, &l, &r, 1, 9999, interrupt);
	if(*interrupt) return;

	if(grimorio->buscar(num, nullptr)) return;
	// ID repetido, se omite la línea

	c.id = num;

	// 								NOMBRE
	r = s->find('|', l);
	if(r == l+1){ *interrupt = true; return; }
	// Columna vacía
	col = s->substr(l, r-l);

	if(col.length() > 31){ *interrupt = true; return; }
	// Nombre más largo que máximo permitido
	if(col.length() == count(&col, ' ')){ *interrupt = true; return; }
	// Solo tiene espacios el nombre

	size_t i = 0;
	for(; i < col.length(); i++)
		c.nombre[i] = col[i];
	c.nombre[i] = '\0';

	// 								COSTE
	l = r+1;
	num = leerNum(s, &l, &r, 0, 9, interrupt);
	if(*interrupt) return;
	c.coste = num;

	// 								ATAQUE
	num = leerNum(s, &l, &r, 0, 99, interrupt);
	if(*interrupt) return;
	c.ataque = num;
	
	col = s->substr(l);
	if(col == "NINGUNO") c.fx = efecto::NINGUNO;
	else if(col == "FUEGO") c.fx = efecto::FUEGO;
	else if(col == "HIELO") c.fx = efecto::HIELO;
	else if(col == "VENENO") c.fx = efecto::VENENO;
	else if(col == "CURACION") c.fx = efecto::CURACION;
	
	else { *interrupt = true; return; }
	// Efecto distinto de los posibles 

	grimorio->insertar(c);
	/* Solo si pasó por todas las revisiones alcanza a llegar
	   hasta este punto y se agrega la carta al AVL		  */

	if(DEBUG >= 1)
	std::cout << " -> ID     : " << c.id		<< '\n'
		  << "    nombre : " << c.nombre	<< '\n'
		  << "    coste  : " << c.coste	<< '\n'
		  << "    ataque : " << c.ataque	<< '\n'
		  << "    efecto : " << c.fx		<< '\n';
	
	return;
}

void procesarBestiario(const std::string* s, tABB* bestiario, bool* interrupt)
{
	Enemigo e;
	std::string col;
	int num;

	// 								ID
	int l{0}, r{0};
	num = leerNum(s, &l, &r, 1, 9999, interrupt);
	if(*interrupt) return;

	if(bestiario->buscar(num, nullptr)) return;
	// ID repetido, se omite la línea

	e.id = num;

	// 								NOMBRE
	r = s->find('|', l);
	if(r == l+1){ *interrupt = true; return; }
	// Columna vacía
	col = s->substr(l, r-l);

	if(col.length() > 31){ *interrupt = true; return; }
	// Nombre más largo que máximo permitido
	if(col.length() == count(&col, ' ')){ *interrupt = true; return; }
	// Solo tiene espacios el nombre

	size_t i = 0;
	for(; i < col.length(); i++)
		e.nombre[i] = col[i];
	e.nombre[i] = '\0';

	// 								VIDA
	l = r+1;
	num = leerNum(s, &l, &r, 1, 9999, interrupt);
	if(*interrupt) return;
	e.vida = num;

	// 								ATAQUE
	num = leerNum(s, &l, &r, 0, 999, interrupt);
	if(*interrupt) return;
	e.ataque = num;
	
	bestiario->insertar(e);
	/* Solo si pasó por todas las revisiones alcanza a llegar
	   hasta este punto y se agrega la carta al ABB		  */

	if(DEBUG >= 1)
	std::cout << " -> ID     : " << e.id		<< '\n'
		  << "    nombre : " << e.nombre	<< '\n'
		  << "    coste  : " << e.vida		<< '\n'
		  << "    ataque : " << e.ataque	<< '\n';
	
	return;
}

void procesarMazo(const std::string* s, const tAVL* grimorio, tPila* mazo, bool* interrupt)
{ 
	if(!isNumeric(s)){ *interrupt = true; return; }

	int id = std::strtol(s->data(), nullptr, 10);
	Carta c;
	if(grimorio->buscar(id, &c)) mazo->push(c);
	/* Si no se encuentra el id en el grimorio, simplemente
	   se ignora la línea; no pasa nada!		       */

	return;
}

void procesarHorda(const std::string* s, const tABB* bestiario, tCola* horda, bool* interrupt)
{ 
	if(!isNumeric(s)){ *interrupt = true; return; }

	int id = std::strtol(s->data(), nullptr, 10);
	Enemigo e;
	if(bestiario->buscar(id, &e)) horda->encolar(e);
	/* Si no se encuentra el id en el bestiario, simplemente
	   se ignora la línea; no pasa nada!			*/

	return;
}

bool cargarInicio(const std::string* path, tAVL* grimorio, tABB* bestiario, tPila* mazo, tCola* horda)
{	
	std::fstream inicio(*path, std::ios::in);
	int i = 0;

	if(!inicio.is_open())
	{ std::cerr << "archivo inexistente"; return error(i); }

	short seccion = -2;

	bool order[4]{false};
	// Grimorio, bestiario, mazo, horda

	std::string input;
	bool header = false;
	bool interrupt;
	while(!inicio.eof())
	{
		std::getline(inicio, input, '\n');
		if(DEBUG >= 1) std::cout << i++ << " : " << input << '\n';
		if(input[0] == '@')
		{
			seccion = transformar(&input);
			if(seccion == -1) return error(i);
	
			if(order[seccion] == true
			||(seccion >= 2 && !(order[0] && order[1]))) return error(i); 
			order[seccion] = true;

			header = true;
		}

		else if(input[0] == '#' || input.length() == 0);
		// Ignorar lineas comentadas o lineas en blanco

		else
		{
			truncarEspacios(&input);
			if(seccion == -2) return error(i);
			// Error de fila antes de leer alguna sección
			if(count(&input, '|') != count(&HEADERS[seccion], '|')) return error(i);
			// Error de distinta cantidad de columnas a la que corresponde
			if(header)
			{
				if(input != HEADERS[seccion]) return error(i);
				header = false;
			}
			else

				if(seccion == 0) procesarGrimorio(&input, grimorio, &interrupt);
				else if(seccion == 1) procesarBestiario(&input, bestiario, &interrupt);
				else if(seccion == 2) procesarMazo(&input, grimorio, mazo, &interrupt);
				else if(seccion == 3) procesarHorda(&input, bestiario, horda, &interrupt);
			if(interrupt) return error(i);
		}
	}

	return true;
}

void cargarComandos(const std::string* path, const std::string* salida, tAVL* grimorio, tABB* bestiario, tPila* mazo, tPila* descarte, tCola* horda,
		    Carta* mano, int* contador, int* turno, int* vida, int* energia)
{
	std::fstream comandos(*path, std::ios::in);

	if(!comandos.is_open())
	{ std::cerr << "archivo inexistente"; return; }

	std::string stringLine;

	std::string comando;
	std::string argumento;
	long argNumerico;

	bool avisoVictoria = false;
	bool derrota = false;

	while(!comandos.eof())
	{
		std::getline(comandos, stringLine, '\n');
		short nArgs = leerArgumentos(&stringLine, &comando, &argumento);
		toMayus(&comando);
		
		if(argCount(&comando) == nArgs)
		{
			toMayus(&comando);
			if(comando == "ROBAR")
				robar(mazo, descarte, mano, contador, derrota);

			else if(comando == "JUGAR")
			{
				if(!isNumeric(&argumento))
					std::cerr << "Tipo de argumento inválido";
				else
				{
					argNumerico = std::strtol(argumento.data(), nullptr, 10);
					jugar(horda, descarte, mano, vida, energia, contador, argNumerico, &avisoVictoria, derrota);
				}
			}

			else if(comando == "DESCARTAR")
			{
				if(!isNumeric(&argumento))
					std::cerr << "Tipo de argumento inválido";
				else
				{
					argNumerico = std::strtol(argumento.data(), nullptr, 10);
					descartar(descarte, mano, contador, argNumerico, derrota);
				}
			}

			else if(comando == "ATACAR")
				atacar(horda, vida, energia, turno, &avisoVictoria, &derrota);

			else if(comando == "IMPRIMIR_MANO")
				imprimirMano(mano, contador);

			else if(comando == "IMPRIMIR_HORDA")
					imprimirHorda(horda);

			else if(comando == "IMPRIMIR_BESTIARIO")
				imprimirBestiario(bestiario);

			else if(comando == "IMPRIMIR_AVL")
				imprimirAVL(grimorio);
		}

		if(comando == "GUARDAR")
		{
			if(nArgs == 0) guardar(grimorio, salida);
			if(nArgs == 1) guardar(grimorio, &argumento);

		}
	}
}

int main(int argc, char* argv[])
{
	
	if(argc <= 3)
	{
		std::cerr
		<< "ERROR : argumentos faltantes\n"
		<< "se debe entregar como argumentos:\n"
		<< "<archivo_inicio.txt>, <archivo_comandos.txt> y <archivo_salida.txt>\n";
		return 1;
	}

	
	std::string inicio(argv[1]);
	std::string comandos(argv[2]);
	std::string salida(argv[3]);
	
	
	tAVL grimorio;
	tABB bestiario;
	tPila mazo;
	tPila descarte;
	tCola horda;

	Carta mano[MAX_MANO];
	int contador{0};
	// Indice del tope del mazo. Valor máximo que puede tomar es MAX_MANO
	
	int turno{0};
	int vida{MAX_VIDA};
	int energia{MAX_ENERGIA};
	
	if(!cargarInicio(&inicio, &grimorio, &bestiario, &mazo, &horda)) return 2;
	cargarComandos(&comandos, &salida , &grimorio, &bestiario, &mazo, &descarte, &horda,
		       mano, &contador, &turno, &vida, &energia);

	return 0;
}
