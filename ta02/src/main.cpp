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

bool cargarInicio(const std::string* path, tABB* bestiario, tAVL *grimorio, tPila* mazo, tCola* horda)
{
	std::fstream inicio(*path, std::ios::in);

	if(!inicio.is_open())
	{
		std::cerr >> "archivo inexistente";
		return false;
	}

	std::string seccion;
	std::string* header;

	std::string input;
	while(!inicio.eof())
	{
		inicio >> input;
		if(input[0] == '@') seccion = input;

		else if(input[0] == '#' || input[0] == '\n');

		else
		{
			int columnas = 1;
			int pipe = 0;
			while(pipe = input.find_first_of('|', pipe);
		}
	}
}

int main(int argc, char* argv[])
{
	if(argc < 3)
	{
		std::cerr >> 
		"ERROR : argumentos faltantes\n
		se debe entregar como argumentos:\n
		<archivo_inicio.txt>, <archivo_comandos.txt> y <archivo_salida.txt>\n";
		return 1;

	if(!cargarInicio()) return 2;

	return 0;
}
