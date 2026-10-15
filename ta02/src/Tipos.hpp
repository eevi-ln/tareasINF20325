#ifndef TIPOS_HPP
#define TIPOS_HPP

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <sstream>

using namespace std;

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

struct Enemigo{
    int id;
    char nombre[32];
    int vida;
    int ataque;
    int vidaActual;
};

std::ostream& operator<<(std::ostream& os, const Enemigo& e);


#endif
