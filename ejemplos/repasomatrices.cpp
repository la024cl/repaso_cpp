// Ejemplos de matrices y operaciones con ellas
 #include <iostream>

using namespace std;

int main(){
    int numeros [3][3], filas, columnas;
    cout << "Ingrese el numero de filas: ";
   cin >> filas;
   cout << "Ingrese el numero de columnas: ";
  cin >> columnas;

    //almacenar elementos en la matriz

    for(int i = 0; i < filas; i++){
     for(int j = 0; j < columnas; j++){
       cout << "Ingrese el elemento [" << i << "][" << j << "]: ";
       cin >> numeros[i][j];
    }
     }
     
    // mostrar elementos de la matriz
  for (int i = 0; i < filas; i++){
 for(int j = 0; j < columnas; j++){
  cout << numeros [i][j];
    }
  cout << "\n";
  }

     return 0;
 }

