#include <iostream>

int main() {
    int tamano = 5; // esto podria venir de un archivo, en vez de estar escrito aqui

    // Pedimos memoria para 5 numeros enteros
    int* numeros = new int[tamano];

    // Los llenamos
    for (int i = 0; i < tamano; i++) {
        numeros[i] = i * 10;
    }

    // Los mostramos
    for (int i = 0; i < tamano; i++) {
        std::cout << numeros[i] << " ";
    }
    std::cout << "\n";

    // Devolvemos la memoria
    delete[] numeros;

    return 0;
}