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

int main(){
    tAVL arbol;

    int n; 
    cin >> n;

    while(n != -1){
        Carta c(n);
        arbol.insertar(c);
        cout << "************************" << endl;
        arbol.print();
        cin >> n;
    }

    arbol.guardarRecorridos(cout);

    
    return 0;
}