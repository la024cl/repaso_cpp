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
    int numeros [5];
    cout << "digite 5 numeros"<< endl;
    int suma = 0;
    for(int i = 0; i < 5; i++){
        cin >> numeros [i];
        suma = suma + numeros [i];
    }
    cout << "La suma de los numeros es: " << suma << endl;
    return 0;
}