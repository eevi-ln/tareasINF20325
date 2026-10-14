#include "ABB.hpp"
#include "AVL.hpp"
#include "Cola.hpp"
#include "Juego.hpp"
#include "Pila.hpp"
#include "Tipos.hpp"

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>

using namespace std;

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
		r = s->find_first_of(' ', l);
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
	long num;
	// usado para inputs numéricos

	int l = 0;
	int r = s->find('|', l);
	if(r == l+1){ *interrupt = true; return; }
	// columna vacía

	col = s->substr(l, r);
	if(!isNumeric(&col)){ *interrupt = true; return; }
	// se entrega texto en lugar de numero
	num = std::strtol(col.data(), nullptr, 10);

	if(!(num >= 1 && num <= 9999)){ *interrupt = true; return; }
	/* ID fuera de los límites dados. strtol se encarga de que 
	   el overflow o underflow de los 32 bits del long no tenga
	   efectos raros como que el número se interprete dentro del 
	   rango [1, 9999].					     */

	c.id = num;
	if(DEBUG==1) std::cout << "ID     : " << num << "\n";

	l = r+1;
	r = s->find('|', r+1);
	if(r == l+1){ *interrupt = true; return; }
	// columna vacía
	col = s->substr(l, r);

	if(col.length() > 31){ *interrupt = true; return; }
	// nombre más largo que máximo permitido
	if(col.length() == count(&col, ' ')){ *interrupt = true; return; }
	// solo tiene espacios el nombre

	if(count(&col, ' ') != 0) truncarEspacios(&col);

	int i = 0;
	for(; i < col.length(); i++)
		c.nombre[i] = col[i];
	c.nombre[i] = '\0';

	if(DEBUG==1) std::cout << "nombre : " << col << "\n";

	return;
}

void procesarBestiario(const std::string* s, tABB* bestiario, bool* interrupt)
{ return; }

void procesarMazo(const std::string* s, tCola* mazo, bool* interrupt)
{ return; }

void procesarHorda(const std::string* s, tPila* horda, bool* interrupt)
{ return; }

bool cargarInicio(const std::string* path, tAVL* grimorio, tABB* bestiario, tCola* mazo, tPila* horda)
{	
	std::fstream inicio(*path, std::ios::in);
	int i = 0;

	if(!inicio.is_open())
	{ std::cerr << "archivo inexistente"; return error(i); }

	Carta tempC;
	Enemigo tempE;
	short seccion = -2;

	bool order[4]{false};
	// grimorio, bestiario, mazo, horda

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
		//ignorar lineas comentadas o lineas en blanco

		else
		{
			if(seccion == -2) return error(i);
			// error de fila antes de leer alguna sección
			if(count(&input, '|') != count(&HEADERS[seccion], '|')) return error(i);
			// error de distinta cantidad de columnas a la que corresponde
			if(header)
			{
				if(input != HEADERS[seccion]) return error(i);
				header = false;
			}
			else

				if(seccion == 0) procesarGrimorio(&input, grimorio, &interrupt);
				else if(seccion == 1) procesarBestiario(&input, bestiario, &interrupt);
				else if(seccion == 2) procesarMazo(&input, mazo, &interrupt);
				else if(seccion == 3) procesarHorda(&input, horda, &interrupt);
			if(interrupt) return error(i);
		}
	}

	return true;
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
	tCola mazo;
	tPila horda;

	if(!cargarInicio(&inicio, &grimorio, &bestiario, &mazo, &horda)) return 2;

	return 0;
}
