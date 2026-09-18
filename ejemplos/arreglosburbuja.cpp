// Ejemplo de burbuja

#include <iostream>
using namespace std;

int main(){
    int numeros[] = {6, 4, 1, 5, 2, 3};
    int i,j, aux;

    for(i=0; i<6; i++){
        for (j=0; j<6; j++){
            if(numeros[j] > numeros[j+1]){
                aux = numeros [j];
                numeros[j] = numeros[j+1];
                numeros[j+1] = aux;
            }
        }
    }

    cout << " Orden ascendente: ";
    for(i=0; i<6; i++){
        cout << numeros[i] << " ";
    }
    
    cout << "\n Orden descendente: ";
    for(i=5; i>=0; i--){
        cout << numeros[i] << " ";
    }
    return 0;
}