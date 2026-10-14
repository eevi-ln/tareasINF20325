#include <iostream>
#include <string>
#include <cstdlib>

enum efecto
{ NINGUNO, FUEGO, HIELO, VENENO, CURACION };

struct Carta{
	int id;
	char nombre[32];
	int coste;
	int ataque;
	efecto fx;
	

    Carta() : id{0} {}

    Carta(int i) : id{i} {}
};

int main()
{
	Carta a(1);
	std::string s = "Hola";
	int i = 0;
	for(; i < s.length(); i++)
		a.nombre[i] = s[i];
	a.nombre[i] = '\0';
	a.coste = 23;
	a.ataque = 9;
	a.fx = efecto::FUEGO;

	Carta b = a;

	std::cout << a.nombre 	<< "\n"
                  << a.coste   	<< "\n"
                  << a.ataque  	<< "\n"
                  << a.fx      	<< "\n";

	std::cout << b.nombre 	<< "\n"
                  << b.coste   	<< "\n"
                  << b.ataque  	<< "\n"
                  << b.fx      	<< "\n";

	std::cout << "-----------------\n";

	a.nombre[2] = 'X';
	std::cout << a.nombre 	<< "\n"
                  << a.coste   	<< "\n"
                  << a.ataque  	<< "\n"
                  << a.fx      	<< "\n";

	std::cout << b.nombre 	<< "\n"
                  << b.coste   	<< "\n"
                  << b.ataque  	<< "\n"
                  << b.fx      	<< "\n";
}
