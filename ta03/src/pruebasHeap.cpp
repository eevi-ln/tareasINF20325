#include <iostream>
#include "EstructurasAuxiliares.hpp"

using namespace std;

int main(){
    int n;
    cin >> n;
    minHeap m(n);

    int a;
    cin >> a;
    while(a!=-1){
        m.insertar(a,a);
        m.print(cout);
        cin >> a;
    }

    cout << "-----------" << endl;
    while(n--){
        m.eliminarMax();
        m.print(cout);
    }
}