#include <iostream>

int main() {
    int filas = 3;
    int columnas = 4;

    // Paso A: pedimos un arreglo de "filas" punteros.
    // Cada casilla de este arreglo va a apuntar a una fila completa.
    char** tablero = new char*[filas];

    // Paso B: para cada fila, pedimos su propia memoria (columnas casillas)
    for (int f = 0; f < filas; f++) {
        tablero[f] = new char[columnas];
    }

    // Ahora podemos usar tablero[f][c] como si fuera una tabla normal
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < columnas; c++) {
            tablero[f][c] = '.'; // llenamos todo con puntos, celdas vacias
        }
    }

    // Pongamos un cristal a mano, en la fila 1, columna 2
    tablero[1][2] = 'X';

    // Mostramos el tablero completo
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < columnas; c++) {
            std::cout << tablero[f][c] << " ";
        }
        std::cout << "\n";
    }

    // Devolvemos la memoria: al REVES de como la pedimos.
    // Primero cada fila...
    for (int f = 0; f < filas; f++) {
        delete[] tablero[f];
    }
    // ...y despues el arreglo de punteros.
    delete[] tablero;

    return 0;
}