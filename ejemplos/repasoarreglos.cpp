// Arreglos, funciones y estructuras: Declaración de arreglos y matrices, paso de parámetros a funciones y creación de tipos complejos con struct2more_horiz.
//Algoritmos elementales: Algoritmos de ordenamiento de Burbuja e Inserción e intuición de complejidad $O(n^2)$2more_horiz.

// Continuando con la explicación de funciones de C++

// Ejemplo 1: vector de numeros enteros y función que calcula la suma de sus elementos

// #include <iostream>
//using namespace std;
// int main(){
   // int numeros [5] = {1, 2, 3, 4, 5};
    // cout << "Guardar 5 numeros"<< endl;
//     int suma = 0;

   // for(int i = 0; i < 5; i++)
 //   suma = suma + numeros [i];
   // cout << "La suma de los numeros es: " << suma << endl;
    
 //   return 0;
// }

// Usando multiplicacion 

#include <iostream>
using namespace std;
int main(){
    float numeros [10] = {0.6, 1.8, 3.5, 4.8, 6.6, 4.4, 2.9, 0.3, 5.5, 10.1};
    cout << "Guardar 10 numeros"<< endl;
    float multiplicacion = 1; 
    for (int i = 0; i < 10; i++)
    multiplicacion = multiplicacion * numeros [i];
    cout << "La multiplicacion de los numeros es: " << multiplicacion << endl;

    return 0;
}