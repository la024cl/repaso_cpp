#ifndef PUZZLE_H
#define PUZZLE_H
#include "Puzzle.h"
#include "Leaderboard.h"
#include <fstream>
#include <string>

// Módulo Puzzle — pareja <apellido1>/<apellido2>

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
    int invalidas;
    int turnos;
};

// --- memoria ---
Puzzle crearPuzzle(int filas, int columnas);
void destruirPuzzle(Puzzle& p);

// --- lectura de archivos ---
bool leerLineaLimpia(std::ifstream& archivo, std::string& destino);
Puzzle leerPuzzle(std::ifstream& archivo);
Puzzle* leerTodosLosPuzzles(std::ifstream& archivo, int& cantidadPuzzles);

// --- consola ---
bool pedirLinea(const std::string& prompt, std::string& destino);
void dibujarPuzzle(const Puzzle& p);
void imprimirEstado(const Puzzle& p, const std::string& fase);
void mostrarVictoria(const Puzzle& p);

// --- reglas ---
bool posicionValida(const Puzzle& p, int fila, int columna);
int contarCapsulasVecinas4(const Puzzle& p, int fila, int columna);
int contarCapsulasVecinas8(const Puzzle& p, int fila, int columna);
bool cristalActivado(const Puzzle& p, int fila, int columna);
void recalcularMargenesActuales(Puzzle& p);
bool margenesCorrectos(const Puzzle& p);
bool puzzleGanado(const Puzzle& p);

// --- conteos y puntaje ---
int contarCapsulasTotales(const Puzzle& p);
int contarCristales(const Puzzle& p);
int contarActivados(const Puzzle& p);
int calcularPuntaje(const Puzzle& p);

// --- acciones del jugador ---
std::string ponerCapsula(Puzzle& p, int filaIndice, int columnaIndice);
std::string retirarCapsula(Puzzle& p, int filaIndice, int columnaIndice);
std::string explorarCelda(Puzzle& p, int filaIndice, int columnaIndice);
void reiniciarPuzzle(Puzzle& p);

// --- ciclo de la partida: true si ganó, false si pausó o se acabó la entrada ---
bool jugarPartida(Puzzle& p);

#endif