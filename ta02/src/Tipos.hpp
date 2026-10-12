#ifndef TIPOS_HPP
#define TIPOS_HPP

using namespace std;

struct Carta{
    int id;
    char[32] nombre;
    int coste;
    int ataque;
    enum efecto{
        NINGUNO, FUEGO, HIELO, VENENO, CURACION
    };
};

struct Enemigo{
    int id;
    char[32] nombre;
    int vida;
    int ataque;
    int vidaActual;

    ostream& operator<<(ostream& os, const Enemigo& e){
        os << e.id << " " << e.nombre << " " << e.vida << " " << e.ataque;
        return os;
    }
};


#endif