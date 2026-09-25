#include <iostream>

const char CRISTAL = 'X';
const char VACIO = '.';
const char CAPSULA = '#';

char** crearTablero(int filas, int columnas) {
    char** tablero = new char*[filas];
    for (int f = 0; f < filas; f++) {
        tablero[f] = new char[columnas];
        for (int c = 0; c < columnas; c++) {
            tablero[f][c] = VACIO; // todo empieza vacio
        }
    }
    return tablero;
}

void destruirTablero(char** tablero, int filas) {
    for (int f = 0; f < filas; f++) {
        delete[] tablero[f];
    }
    delete[] tablero;
}

void dibujarTablero(char** tablero, int filas, int columnas) {
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < columnas; c++) {
            std::cout << tablero[f][c] << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    int filas = 3;
    int columnas = 4;

    char** tablero = crearTablero(filas, columnas);

    tablero[0][0] = CRISTAL;
    tablero[1][2] = CAPSULA;

    dibujarTablero(tablero, filas, columnas);

    destruirTablero(tablero, filas);

    return 0;
}