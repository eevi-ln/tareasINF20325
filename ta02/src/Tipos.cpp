#include "Tipos.hpp"

std::ostream& operator<<(std::ostream& os, const Enemigo& e){
        os << e.id << " " << e.nombre << " " << e.vida << " " << e.ataque;
        return os;
    }
