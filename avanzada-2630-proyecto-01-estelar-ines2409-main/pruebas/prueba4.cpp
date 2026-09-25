#include <iostream>
#include <string>

const char CRISTAL = 'X';
const char VACIO = '.';
const char CAPSULA = '#';

struct Puzzle {
    std::string nombre;
    int filas;
    int columnas;
    char** tablero;
    int* margenFilaRequerido;
    int* margenColumnaRequerido;
    int* margenFilaActual;
    int* margenColumnaActual;
};

// Pide toda la memoria que necesita un puzzle de "filas" x "columnas".
// Todavia no llena los margenes requeridos ni el tablero con datos reales
// (eso viene despues, cuando leamos el archivo) — aqui solo dejamos todo
// creado y en ceros/vacio, listo para llenarse.
Puzzle crearPuzzle(int filas, int columnas) {
    Puzzle p;
    p.filas = filas;
    p.columnas = columnas;

    p.tablero = new char*[filas];
    for (int f = 0; f < filas; f++) {
        p.tablero[f] = new char[columnas];
        for (int c = 0; c < columnas; c++) {
            p.tablero[f][c] = VACIO;
        }
    }

    p.margenFilaRequerido = new int[filas];
    p.margenFilaActual = new int[filas];
    for (int f = 0; f < filas; f++) {
        p.margenFilaRequerido[f] = 0;
        p.margenFilaActual[f] = 0;
    }

    p.margenColumnaRequerido = new int[columnas];
    p.margenColumnaActual = new int[columnas];
    for (int c = 0; c < columnas; c++) {
        p.margenColumnaRequerido[c] = 0;
        p.margenColumnaActual[c] = 0;
    }

    return p;
}

// Devuelve TODA la memoria que crearPuzzle pidio. El orden de los delete[]
// no importa entre campos distintos, pero DENTRO del tablero si importa:
// primero cada fila, despues el arreglo de filas (igual que antes).
void destruirPuzzle(Puzzle& p) {
    for (int f = 0; f < p.filas; f++) {
        delete[] p.tablero[f];
    }
    delete[] p.tablero;

    delete[] p.margenFilaRequerido;
    delete[] p.margenFilaActual;
    delete[] p.margenColumnaRequerido;
    delete[] p.margenColumnaActual;
}

void dibujarPuzzle(const Puzzle& p) {
    std::cout << "Puzzle: " << p.nombre << "\n";
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            std::cout << p.tablero[f][c] << " ";
        }
        std::cout << p.margenFilaActual[f] << "/" << p.margenFilaRequerido[f] << "\n";
    }
    for (int c = 0; c < p.columnas; c++) {
        std::cout << p.margenColumnaActual[c] << " ";
    }
    std::cout << "\n";
    for (int c = 0; c < p.columnas; c++) {
        std::cout << p.margenColumnaRequerido[c] << " ";
    }
    std::cout << "\n";
}

int main() {
    Puzzle p = crearPuzzle(3, 4);
    p.nombre = "Prueba";

    // A mano, para probar (esto despues vendra del archivo)
    p.tablero[0][0] = CRISTAL;
    p.margenFilaRequerido[0] = 1;
    p.margenColumnaRequerido[0] = 1;

    dibujarPuzzle(p);

    destruirPuzzle(p);

    return 0;
}