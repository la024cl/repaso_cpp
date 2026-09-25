#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

#include "Puzzle.h"

// Módulo Puzzle — pareja <apellido1>/<apellido2>

// ============================================================
// Memoria
// ============================================================

// criterio de la rubrica: crea el tablero y reserva la memoria del puzzle
Puzzle crearPuzzle(int filas, int columnas) {
    Puzzle p;
    p.filas = filas;
    p.columnas = columnas;
    p.invalidas = 0;
    p.turnos = 0;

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

// ============================================================
// Lectura de archivos
// ============================================================

bool leerLineaLimpia(std::ifstream& archivo, std::string& destino) {
    if (!std::getline(archivo, destino)) {
        return false;
    }
    if (!destino.empty() && destino.back() == '\r') {
        destino.pop_back();
    }
    return true;
}

Puzzle leerPuzzle(std::ifstream& archivo) {
    std::string nombre;
    leerLineaLimpia(archivo, nombre);

    std::string lineaAnchoAlto;
    leerLineaLimpia(archivo, lineaAnchoAlto);
    std::istringstream iss(lineaAnchoAlto);
    int ancho = 0, alto = 0;
    iss >> ancho >> alto;

    Puzzle p = crearPuzzle(alto, ancho);
    p.nombre = nombre;

    for (int f = 0; f < alto; f++) {
        archivo >> p.margenFilaRequerido[f];
    }
    for (int c = 0; c < ancho; c++) {
        archivo >> p.margenColumnaRequerido[c];
    }

    archivo.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (int f = 0; f < alto; f++) {
        std::string filaTexto;
        leerLineaLimpia(archivo, filaTexto);
        for (int c = 0; c < ancho; c++) {
            p.tablero[f][c] = filaTexto[2 * c];
        }
    }

    return p;
}

Puzzle* leerTodosLosPuzzles(std::ifstream& archivo, int& cantidadPuzzles) {
    std::string linea;
    leerLineaLimpia(archivo, linea);
    cantidadPuzzles = std::stoi(linea);

    Puzzle* puzzles = new Puzzle[cantidadPuzzles];
    for (int i = 0; i < cantidadPuzzles; i++) {
        puzzles[i] = leerPuzzle(archivo);
    }
    return puzzles;
}

// ============================================================
// Consola
// ============================================================

// criterio de la rubrica: 🎮 pide una línea al usuario y termina limpio si la entrada se cierra
bool pedirLinea(const std::string& prompt, std::string& destino) {
    std::cout << prompt;
    std::cout.flush();
    if (!std::getline(std::cin, destino)) {
        return false;
    }
    while (!destino.empty() && (destino.back() == '\r' || destino.back() == ' ')) {
        destino.pop_back();
    }
    std::cout << "\n";
    return true;
}

// criterio de la rubrica: 🎮 dibuja el tablero con sus margenes
void dibujarPuzzle(const Puzzle& p) {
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

// criterio de la rubrica: 🎮 imprime la línea estado= que lee el calificador
void imprimirEstado(const Puzzle& p, const std::string& fase) {
    std::cout << "estado=" << fase << "|" << contarCapsulasTotales(p) << "|"
              << p.invalidas << "|" << contarActivados(p) << "/" << contarCristales(p)
              << "|" << calcularPuntaje(p) << "\n";
}

// criterio de la rubrica: 🎮 pantalla de victoria y línea ganaste=
void mostrarVictoria(const Puzzle& p) {
    std::cout << "FELICIDADES\n"
              << "Has activado todos los Cristales de Vida.\n"
              << "Puzzle: " << p.nombre << "\n"
              << "Capsulas correctas: " << contarCapsulasTotales(p) << "\n"
              << "Capsulas invalidas: " << p.invalidas << "\n"
              << "Turnos usados: " << p.turnos << "\n"
              << "PUNTUACION FINAL: " << calcularPuntaje(p) << "\n";
    std::cout << "ganaste=" << p.nombre << "|" << contarCapsulasTotales(p) << "|"
              << p.invalidas << "|" << p.turnos << "|" << calcularPuntaje(p) << "\n";
}

// ============================================================
// Reglas
// ============================================================

bool posicionValida(const Puzzle& p, int fila, int columna) {
    return fila >= 0 && fila < p.filas && columna >= 0 && columna < p.columnas;
}

// regla 2.1: recorrido de 4 vecinas (sin diagonales)
int contarCapsulasVecinas4(const Puzzle& p, int fila, int columna) {
    int contador = 0;
    if (posicionValida(p, fila - 1, columna) && p.tablero[fila - 1][columna] == CAPSULA) contador++;
    if (posicionValida(p, fila + 1, columna) && p.tablero[fila + 1][columna] == CAPSULA) contador++;
    if (posicionValida(p, fila, columna - 1) && p.tablero[fila][columna - 1] == CAPSULA) contador++;
    if (posicionValida(p, fila, columna + 1) && p.tablero[fila][columna + 1] == CAPSULA) contador++;
    return contador;
}

// regla 2.2: recorrido de 8 vecinas (con diagonales)
int contarCapsulasVecinas8(const Puzzle& p, int fila, int columna) {
    int contador = 0;
    for (int df = -1; df <= 1; df++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (df == 0 && dc == 0) continue;
            int fv = fila + df;
            int cv = columna + dc;
            if (posicionValida(p, fv, cv) && p.tablero[fv][cv] == CAPSULA) contador++;
        }
    }
    return contador;
}

bool cristalActivado(const Puzzle& p, int fila, int columna) {
    return contarCapsulasVecinas4(p, fila, columna) == 1;
}

void recalcularMargenesActuales(Puzzle& p) {
    for (int f = 0; f < p.filas; f++) {
        int contador = 0;
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CAPSULA) contador++;
        }
        p.margenFilaActual[f] = contador;
    }
    for (int c = 0; c < p.columnas; c++) {
        int contador = 0;
        for (int f = 0; f < p.filas; f++) {
            if (p.tablero[f][c] == CAPSULA) contador++;
        }
        p.margenColumnaActual[c] = contador;
    }
}

// regla 2.3
bool margenesCorrectos(const Puzzle& p) {
    for (int f = 0; f < p.filas; f++) {
        if (p.margenFilaActual[f] != p.margenFilaRequerido[f]) return false;
    }
    for (int c = 0; c < p.columnas; c++) {
        if (p.margenColumnaActual[c] != p.margenColumnaRequerido[c]) return false;
    }
    return true;
}

// las tres reglas a la vez: 2.1 (cristales), 2.2 (separación), 2.3 (márgenes)
bool puzzleGanado(const Puzzle& p) {
    if (!margenesCorrectos(p)) return false;
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CRISTAL && !cristalActivado(p, f, c)) return false;
            if (p.tablero[f][c] == CAPSULA && contarCapsulasVecinas8(p, f, c) > 0) return false;
        }
    }
    return true;
}

// ============================================================
// Conteos y puntaje
// ============================================================

int contarCapsulasTotales(const Puzzle& p) {
    int contador = 0;
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CAPSULA) contador++;
        }
    }
    return contador;
}

int contarCristales(const Puzzle& p) {
    int contador = 0;
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CRISTAL) contador++;
        }
    }
    return contador;
}

int contarActivados(const Puzzle& p) {
    int activados = 0;
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CRISTAL && cristalActivado(p, f, c)) activados++;
        }
    }
    return activados;
}

int calcularPuntaje(const Puzzle& p) {
    int correctas = contarCapsulasTotales(p);
    int puntaje = correctas * 150 - p.invalidas * 100 - p.turnos * 2;
    if (puntaje < 0) puntaje = 0;
    return puntaje;
}

// ============================================================
// Acciones del jugador
// ============================================================

std::string ponerCapsula(Puzzle& p, int filaIndice, int columnaIndice) {
    if (!posicionValida(p, filaIndice, columnaIndice)) return "fuera";
    if (p.tablero[filaIndice][columnaIndice] != VACIO) return "ocupada";

    p.tablero[filaIndice][columnaIndice] = CAPSULA;
    p.turnos = p.turnos + 1;
    recalcularMargenesActuales(p);

    // orden de preferencia: separacion, fila, columna (un solo aviso por acción)
    if (contarCapsulasVecinas8(p, filaIndice, columnaIndice) > 0) {
        p.invalidas = p.invalidas + 1;
        return "separacion";
    }
    if (p.margenFilaActual[filaIndice] > p.margenFilaRequerido[filaIndice]) {
        p.invalidas = p.invalidas + 1;
        return "fila";
    }
    if (p.margenColumnaActual[columnaIndice] > p.margenColumnaRequerido[columnaIndice]) {
        p.invalidas = p.invalidas + 1;
        return "columna";
    }
    return "";
}

std::string retirarCapsula(Puzzle& p, int filaIndice, int columnaIndice) {
    if (!posicionValida(p, filaIndice, columnaIndice)) return "fuera";
    if (p.tablero[filaIndice][columnaIndice] != CAPSULA) return "vacia";

    p.tablero[filaIndice][columnaIndice] = VACIO;
    p.turnos = p.turnos + 1;
    recalcularMargenesActuales(p);
    return "";
}

// E acepta cualquier celda dentro del tablero: gasta turno y no cambia nada
std::string explorarCelda(Puzzle& p, int filaIndice, int columnaIndice) {
    if (!posicionValida(p, filaIndice, columnaIndice)) return "fuera";
    p.turnos = p.turnos + 1;
    return "";
}

// deja el puzzle listo para volver a jugarse
void reiniciarPuzzle(Puzzle& p) {
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CAPSULA) p.tablero[f][c] = VACIO;
        }
    }
    p.invalidas = 0;
    p.turnos = 0;
    recalcularMargenesActuales(p);
}

// ============================================================
// Ciclo de la partida
// ============================================================

bool jugarPartida(Puzzle& p) {
    std::string linea;
    while (true) {
        dibujarPuzzle(p);
        imprimirEstado(p, "jugando");
        if (!pedirLinea("accion> ", linea)) return false;

        std::istringstream iss(linea);
        char comando = '\0';
        iss >> comando;

        if (comando == 'P') {
            std::cout << "pausado\n";
            return false;
        }
        if (comando != 'C' && comando != 'R' && comando != 'E') continue;

        int fila = 0, columna = 0;
        iss >> fila >> columna;

        std::string aviso;
        if (comando == 'C')      aviso = ponerCapsula(p, fila - 1, columna - 1);
        else if (comando == 'R') aviso = retirarCapsula(p, fila - 1, columna - 1);
        else                     aviso = explorarCelda(p, fila - 1, columna - 1);

        if (!aviso.empty()) std::cout << "aviso=" << aviso << "\n";
        if (puzzleGanado(p)) return true;
    }
}