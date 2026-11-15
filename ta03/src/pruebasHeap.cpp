#include <iostream>
#include "EstructurasAuxiliares.hpp"

using namespace std;

int main(){
    int n;
    cin >> n;
    minHeap m(n);

    cin >> n;
    while(n!=-1){
        m.insertar(n,n);
        m.print();
        cin >> n;
    }
}