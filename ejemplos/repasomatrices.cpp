// Ejemplos de matrices y operaciones con ellas
// #include <iostream>

// using namespace std;

// int main(){
   // int numeros [2][2], filas, columnas;
  //  cout << "Ingrese el numero de filas: ";
  //  cin >> filas;
  //  cout << "Ingrese el numero de columnas: ";
  //  cin >> columnas;

    //almacenar elementos en la matriz
  //  for(int i = 0; i < filas; i++){
  //      for(int j = 0; j < columnas; j++){
   //         cout << "Ingrese el elemento [" << i << "][" << j << "]: ";
  //          cin >> numeros[i][j];
 //       }
   // }
    // mostrar elementos de la matriz
  //  for (int i = 0; i < filas; i++){
   // for(int j = 0; j < columnas; j++){
   //     cout << numeros [i][j];
   // }
 //   cout << "\n";
//    }

    // return 0;
// }

//2DO EJEMPLO

#include <iostream>
using namespace std;

int main() {
    int filas, columnas;
    int matriz[3][3];

    cout << "Ingrese el numero de filas: ";
    cin >> filas;
    cout << "Ingrese el numero de columnas: ";
    cin >> columnas;

    if (filas > 3 || columnas > 3) {
        cout << "La matriz solo admite maximo 3x3" << endl;
        return 1;
    }

    // almacenar elementos
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << "Ingrese el elemento [" << i << "][" << j << "]: ";
            cin >> matriz[i][j];
        }
    }

    // diagonal principal
    cout << "Diagonal principal: ";
    for (int i = 0; i < filas && i < columnas; i++) {
        cout << matriz[i][i] << " ";
    }
    cout << "\n";

    return 0;
}