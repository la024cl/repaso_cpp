// Ejemplo de funciones encontrar el mayor de tres numeros

#include <iostream>
using namespace std;
// Prototipo de la funcion
float Maximo(float a, float b, float c);

// menu principal
int main(){
    float n1, n2, n3;
    cout << "Ingrese tres numeros: ";
    cin >> n1 >> n2 >> n3;
    float mayor;
    mayor = Maximo(n1, n2, n3);
    cout << "El mayor es: " << mayor << endl;
    return 0;
}

// Definicion de la funcion
float Maximo(float a, float b, float c){
    float max;
    if(a > b && a > c){
        max = a;
    } else if(b > c){
        max = b;
    } else {
        max = c;
    }
    return max;
}

