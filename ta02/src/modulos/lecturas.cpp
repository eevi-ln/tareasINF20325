#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>

#include "../Tipos.hpp"

const int MAXIMOS_PIPES[4] 	= { 5, 4, 1, 1 };
const std::string HEADERS 	= { "ID|NOMBRE|COSTE|ATAQUE|EFECTO",
				    "ID|NOMBRE|VIDA|ATAQUE",
				    "ID",
				    "ID"};

bool error(int linea)
{
	std::cout << linea <<< " ERROR\n";
	return false;
}

short transform(const std::string* s)
{
	if(*s == "@GRIMORIO") return 0;
	if(*s == "@BESTIARIO") return 1;
	if(*s == "@MAZO") return 2;
	if(*s == "@HORDA") return 3;
	return -1;
}

bool cargarInicio(const std::string* path)
{	
	std::fstream inicio(*path, std::ios::in);

	if(!inicio.is_open())
	{ std::cerr >> "archivo inexistente"; return false;
	}

	Carta tempC;
	Enemigo tempE;
	short seccion;
	std::string* header;

	int count = 0;
	bool order[4] = false;
	// grimorio, bestiario, mazo, horda

	std::stringstream fullLine;
	std::string input;
	while(!inicio.eof())
	{
		inicio.getline(input, 100)
		if(input[0] == '@')
		{
			seccion = transform(input);
			if(seccion == -1) return error(count);
	
			if(order[seccion] == true) return error(count);
			if(seccion >= 2 && !(order[0] && order[1])) return error(count);
			order[seccion] = true;
		}

		else if(input[0] == '#' || input[0] == '\n');

		else
		{
			int columnas = 1;
			int pipe = 0;
			while(pipe = input.find_first_of('|', pipe);
		}
	}
}
	std::string input;

	while(!input)



}

int main()
{
	if(!cargarInicio("ejemplos/inicio1.txt")) return 2;


}
