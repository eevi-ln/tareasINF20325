#include "ABB.hpp"
#include "AVL.hpp"
#include "Cola.hpp"
#include "Juego.hpp"
#include "Pila.hpp"

const unsigned char DEBUG = 0;

bool error(int linea)
{
	std::cout << linea << " ERROR\n";
	return false;
}

const std::string HEADERS[] 	= { "ID|NOMBRE|COSTE|ATAQUE|EFECTO",
				    "ID|NOMBRE|VIDA|ATAQUE",
				    "ID",
				    "ID"};

void toMayus(std::string* s)
{
	for(int i = 0; i < s->length(); i++)
		s->at(i) -= ((s->at(i) >= 'a' && s->at(i) <= 'z') ? ('a'-'A') : 0);
}

int count(const std::string* s, char c)
{
	int result = 0;
	for(int i = 0; i < s->length(); i++) 
		if(s->at(i) == c) result++;

	return result;
}
void truncarEspacios(std::string* s)
{
	std::string result{};

	short l{0}, r{0};
	while(l != -1 && r != -1)
	{
		l = s->find_first_not_of(' ', r);
		r = s->find(' ', l);
		if(DEBUG==2) std::cout << "l : " << l << "\n";
		if(DEBUG==2) std::cout << "r : " << r << "\n";
		if(l != -1 && r != -1)
			result += s->substr(l, r-l+1);
		if(DEBUG==2) std::cout << result << '|' << "\n";
	}
	while(result.at(result.length()-1) == ' ') result.pop_back();
	*s = result;
}

bool isNumeric(const std::string* s)
{
	for(int i = 0; i < s->length(); i++) 
		if(!(s->at(i) >= '0' && s->at(i) <= '9') || s->at(0) == '0')
			return false;

	return true;
}

int leerNum(const std::string* s, int* l, int* r, int minim, int maxim, bool* interrupt)
{	
	long num;
	*r = s->find('|', *l);
	if(*r == (*l)+1){ *interrupt = true; return -1; }
	// Error de columna vacía

	std::string col = s->substr(*l, *r);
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

short transformar(const std::string* s)
{
	if(*s == "@GRIMORIO") return 0;
	if(*s == "@BESTIARIO") return 1;
	if(*s == "@MAZO") return 2;
	if(*s == "@HORDA") return 3;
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
	if(DEBUG==1) std::cout << "ID     : " << num << "\n";

	// 								NOMBRE
	l = r+1;
	r = s->find('|', l);
	if(r == l+1){ *interrupt = true; return; }
	// Columna vacía
	col = s->substr(l, r);

	if(col.length() > 31){ *interrupt = true; return; }
	// Nombre más largo que máximo permitido
	if(col.length() == count(&col, ' ')){ *interrupt = true; return; }
	// Solo tiene espacios el nombre

	if(count(&col, ' ') != 0) truncarEspacios(&col);

	int i = 0;
	for(; i < col.length(); i++)
		c.nombre[i] = col[i];
	c.nombre[i] = '\0';

	if(DEBUG==1) std::cout << "NOMBRE : " << col << "\n";

	// 								COSTE
	num = leerNum(&col, &l, &r, 0, 9, interrupt);
	if(*interrupt) return;
	c.coste = num;
	if(DEBUG==1) std::cout << "COSTE  : " << num << "\n";

	// 								ATAQUE
	num = leerNum(&col, &l, &r, 0, 9, interrupt);
	if(*interrupt) return;
	c.ataque = num;
	if(DEBUG==1) std::cout << "ATAQUE : " << num << "\n";

	col = s->substr(l);
	if(*s == "NINGUNO") c.fx = efecto::NINGUNO;
	else if(*s == "FUEGO") c.fx = efecto::FUEGO;
	else if(*s == "HIELO") c.fx = efecto::HIELO;
	else if(*s == "VENENO") c.fx = efecto::VENENO;
	else if(*s == "CURACION") c.fx = efecto::CURACION;
	
	else { *interrupt = true; return; }
	// Efecto distinto de los posibles 

	grimorio->insertar(c);
	/* Solo si pasó por todas las revisiones alcanza a llegar
	   hasta este punto y se agrega la carta al AVL		  */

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
	if(DEBUG==1) std::cout << "ID     : " << num << "\n";

	// 								NOMBRE
	l = r+1;
	r = s->find('|', l);
	if(r == l+1){ *interrupt = true; return; }
	// Columna vacía
	col = s->substr(l, r);

	if(col.length() > 31){ *interrupt = true; return; }
	// Nombre más largo que máximo permitido
	if(col.length() == count(&col, ' ')){ *interrupt = true; return; }
	// Solo tiene espacios el nombre

	if(count(&col, ' ') != 0) truncarEspacios(&col);

	int i = 0;
	for(; i < col.length(); i++)
		e.nombre[i] = col[i];
	e.nombre[i] = '\0';

	if(DEBUG==1) std::cout << "NOMBRE : " << col << "\n";

	// 								VIDA
	num = leerNum(&col, &l, &r, 0, 9, interrupt);
	if(*interrupt) return;
	e.vida= num;
	if(DEBUG==1) std::cout << "COSTE  : " << num << "\n";

	// 								ATAQUE
	num = leerNum(&col, &l, &r, 0, 9, interrupt);
	if(*interrupt) return;
	e.ataque = num;
	if(DEBUG==1) std::cout << "ATAQUE : " << num << "\n";

	bestiario->insertar(e);
	/* Solo si pasó por todas las revisiones alcanza a llegar
	   hasta este punto y se agrega el enemigo al ABB	  */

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

	Carta tempC;
	Enemigo tempE;
	short seccion = -2;

	bool order[4]{false};
	// Grimorio, bestiario, mazo, horda

	std::string input;
	bool header = false;
	bool interrupt;
	while(!inicio.eof())
	{
		std::getline(inicio, input, '\n');
		if(input[0] == '@')
		{
			seccion = transformar(&input);
			if(seccion == -1) return error(i);
	
			if(order[seccion] == true) return error(i); if(seccion >= 2 && !(order[0] && order[1])) return error(i);
			order[seccion] = true;

			header = true;
		}

		else if(input[0] == '#' || input[0] == '\n');
		// Ignorar lineas comentadas o lineas en blanco

		else
		{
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

bool cargarComandos(const std::string* path, tAVL* grimorio, tABB* bestiario, tPila* mazo, tPila* descarte, tCola* horda,
		    Carta* mano, int* contador, int* turno, int* vida, int* energia)
{
	std::fstream comandos(*path, std::ios::in);
	int i = 0;

	if(!comandos.is_open())
	{ std::cerr << "archivo inexistente"; return error(i); }

	std::string comando;
	std::string argumento;
	std::string stringLine;
	while(!comandos.eof())
	{
		std::getline(comandos, stringLine, '\n');
		std::istringstream streamLine(input);

		streamLine >> comando;
		toMayus(*comando);
		if(comando == "ROBAR")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				robar(mazo, descarte, mano, contador);
		}
		else if(commando == "JUGAR")
		{
			streamLine >> argumento;
			streamLine >> commando;
			if(comando.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				robar(mazo, descarte, mano, contador);
		}
		else if(commando == "DESCARTAR")
		{

		}
		else if(commando == "ATACAR")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				atacar(horda, mano, vida, energia, turno);

		}
		else if(commando == "IMPRIMIR_MANO")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				imprimirMano(mano, contador);
		}
		else if(commando == "IMPRIMIR_HORDA")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				imprimirHorda(horda);
		}
		else if(commando == "IMPRIMIR_BESTIARIO")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				imprimirBestiario(bestiario);
		}
		else if(commando == "IMPRIMIR_AVL")
		{
			streamLine >> argumento;
			if(argumento.length() != 0)
				std::cerr << "Se recibió más argumentos de los necesarios";
			else
				imprimirAVL(grimorio);
		}
		else if(commando == "GUARDAR")
		{

		}
		else
		{
			std::cerr << "Comando desconocido\n";
		}


	}
}

int main(int argc, char* argv[])
{
	if(argc < 3)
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
	if(!cargarComandos(&comandos, &grimorio, &bestiario, &mazo, &descarte, &horda,
			   mano, &contador, &turno, &vida, &energia)) return 2;

	return 0;
}
