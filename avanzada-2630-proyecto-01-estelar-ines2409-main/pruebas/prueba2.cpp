#include <iostream>

// Esta funcion pide la memoria del tablero y lo llena de puntos ('.')
// Recibe filas y columnas como parametros: numeros que le pasas desde afuera.
// Devuelve el tablero ya creado (el puntero doble que vimos antes).
char** crearTablero(int filas, int columnas) {
    char** tablero = new char*[filas];
    for (int f = 0; f < filas; f++) {
        tablero[f] = new char[columnas];
        for (int c = 0; c < columnas; c++) {
            tablero[f][c] = '.';
        }
    }
    return tablero;
}

// Esta funcion devuelve la memoria del tablero.
// Necesita saber cuantas filas tiene, para saber cuantas veces hacer delete[].
void destruirTablero(char** tablero, int filas) {
    for (int f = 0; f < filas; f++) {
        delete[] tablero[f];
    }
    delete[] tablero;
}

// Esta funcion dibuja el tablero en pantalla.
void dibujarTablero(char** tablero, int filas, int columnas) {
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < columnas; c++) {
            std::cout << tablero[f][c] << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    int filas, columnas;

    std::cout << "Ancho? ";
    std::cin >> columnas;
    std::cout << "Alto? ";
    std::cin >> filas;

    char** tablero = crearTablero(filas, columnas);

    // Ponemos un cristal a mano, para probar
    tablero[0][0] = 'X';

    dibujarTablero(tablero, filas, columnas);

    destruirTablero(tablero, filas);

    return 0;
}