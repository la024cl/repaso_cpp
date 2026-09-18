// ejemplo de inserción

#include <iostream>
using namespace std;
int main(){
    int numeros[] = {10, 1, 8, 3, 15, 4};
    int i, pos, aux;

    for(i=0; i<6; i++){
        pos = i;
        aux = numeros[i];

        while((pos>0) && (numeros[pos-1] > aux)){
            numeros[pos] = numeros[pos-1];
            pos--;
        }
        numeros[pos] = aux;
    }
    cout << "Orden ascendente: ";
    for(i=0; i<6; i++){
        cout << numeros[i] << " ";
    }
    return 0;
}