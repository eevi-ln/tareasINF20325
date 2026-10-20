#include "Tipos.hpp"

std::ostream& operator<<(std::ostream& os, const Enemigo& e){
        os << e.id << " " << e.nombre << " vida=" << e.vida << " atk=" << e.ataque;
        return os;
    }
