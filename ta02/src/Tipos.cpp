#include "Tipos.hpp"

/*****
* std::ostream& operator<<
******
* Operador << para Enemigo, añade el id, el nombre, la vida y el ataque a un flujo ostream
******
* Input:
* std::ostream& os: el flujo ostream
* const Enemigo& e: el enemigo
******
* Returns:
* std::ostream&: el flujo con el enemigo añadido para poder concatenarlo con mas cosas
*****/
std::ostream& operator<<(std::ostream& os, const Enemigo& e){
        os << e.id << " " << e.nombre << " vida=" << e.vida << " atk=" << e.ataque;
        return os;
    }
