#include <iostream>
#include "Logistica.hpp"

using namespace std;

int main(){
    char c;
    cin >> c;
    if(c == 'g'){
        int n;
        cout << "cantidad de nodos: ";
        cin >> n;

        grafo g(n);

        int a, b;
        cin >> a >> b;
        
        while(a >= 0 && b >= 0){
            g.insertarArco(a,b);
            g.print(cout);
            cout << endl;
            cin >> a >> b;
        }

        cout << "----------Grados----------" << endl;

        cin >> a;
        while(a != -1){
            cout << "δ("<< a << ") = " << g.grado(a) << endl;
            cin >> a; 
        }

        cout << "----------cosulta de arcos----------" << endl;

        cin >> a >> b;
        while(a != -1 && b != -1){
            if(g.arco(a,b)){
                cout << "existe acro entre " << a << " y " << b << endl;
            }else{
                cout << "no existe acro entre " << a << " y " << b << endl;
            }
            cin >> a >> b;
        }

        cout << "----------nodo con más grado----------" << endl;
        cout << hub(g) << " Con grado " << g.grado(hub(g))  << endl;

        cout << "----------zonas conexas----------" << endl;
        cout << zonas(g) << endl;

        cout << "----------nodos criticos----------" << endl;
        lista* L;
        L = criticos(g);
        L->print(cout);

        cout << endl;

        cout << "----------sugerir----------" << endl;
        cin >> a;
        
        while(a != -1){
            cout << "nodo " << a << endl;
            L = sugerir(g, a);
            L->print(cout);
            cin >> a;
        }

        cout << "----------cobertura----------" << endl;
        cin >> a;
        
        while(a != -1){
            cout << "nodo " << a << endl;
            cout << cobertura(g,a) << endl;
            cin >> a;
        }
    }else if(c == 'd'){
        int n;
        cout << "cantidad de nodos: ";
        cin >> n;

        digrafo g(n);

        int a, b, p;
        cin >> a >> b >> p;
        
        while(a >= 0 && b >= 0){
            g.insertarArco(a,b, p);
            g.print(cout);
            cout << endl;
            cin >> a >> b >> p;
        }

        cout << "----------Grados----------" << endl;

        cin >> a;
        while(a != -1){
            cout << "δ("<< a << ") = " << g.grado(a) << endl;
            cin >> a; 
        }

        cout << "----------cosulta de arcos----------" << endl;

        cin >> a >> b;
        while(a != -1 && b != -1){
            if(g.arco(a,b)){
                cout << "existe acro entre " << a << " y " << b << endl;
            }else{
                cout << "no existe acro entre " << a << " y " << b << endl;
            }
            cin >> a >> b;
        }

        cout << "----------Nodos en congestion----------" << endl;

        congestion(g)->print(cout);

        cout << "----------Rutas optimas----------" << endl;

        cin >> a >> b;
        while(a != -1 && b != -1){
            int* costo = new int;
            ruta(g,a,b,costo)->print(cout);
            cout << "costo: " << *costo << endl;
            cin >> a >> b;
        }

        
    }
    
    return 0;
}