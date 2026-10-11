#ifndef TIPOS_HPP
#define TIPOS_HPP

struct Carta{
    int id;
    char[32] nombre;
    int coste;
    int ataque;
    enum efecto{

    }
};

struct Enemigo{
    int id;
    char[32] nombre;
    int vida;
    int ataque;
    int vidaActual;
};


#endif
