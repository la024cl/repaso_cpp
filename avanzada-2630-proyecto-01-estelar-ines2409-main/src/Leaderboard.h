#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <cstddef>
#include <string>

// Módulo Leaderboard — pareja <apellido1>/<apellido2>

// --- constantes del formato binario (§6) ---
const size_t CECC_TAM_CABECERA = 8;         // bytes de la cabecera del archivo
const size_t CECC_LARGO_NOMBRE = 20;        // nombre de puzzle y de jugador
const size_t CECC_LARGO_FECHA = 19;         // "YYYY-MM-DD HH:MM:SS"
const size_t CECC_TAM_MARCA = 43;           // 20 + 4 + 19
const size_t CECC_TAM_BLOQUE_CABECERA = 21; // nombre (20) + cuántos jugadores (1)
const int CECC_MAX_MARCAS = 10;             // máximo de marcas por puzzle
const int CECC_VERSION = 1;

// Una marca: un jugador, su puntaje y cuándo lo logró
struct Marca {
    std::string jugador;
    int puntaje = 0;
    std::string fecha;
};

// Todas las marcas de un puzzle, ya ordenadas de mayor a menor
struct BloqueLeaderboard {
    std::string puzzle;
    int cantidad = 0;      // marcas guardadas
    int capacidad = 0;     // tamaño del arreglo pedido con new[]
    Marca* marcas = nullptr;
};

// El leaderboard completo: un bloque por puzzle, en el orden del archivo
struct Leaderboard {
    int cantidad = 0;      // bloques usados
    BloqueLeaderboard* bloques = nullptr;
};

Leaderboard crearLeaderboardVacio();
void destruirLeaderboard(Leaderboard& t);

// Lee leaderboard.bin. Devuelve el diagnóstico que va después de "tabla=":
// "correcta", "archivo nuevo", "firma incorrecta", "version N desconocida" o "truncado"
std::string cargarLeaderboard(Leaderboard& t, const std::string& ruta);

// Reescribe el archivo completo, ya ordenado. Devuelve false si no pudo escribir
bool guardarLeaderboard(const Leaderboard& t, const std::string& ruta);

// Inserta una marca en el bloque de su puzzle (lo crea de último si no existe)
void agregarMarca(Leaderboard& t, const std::string& puzzle, const std::string& jugador,
                  int puntaje, const std::string& fecha);

void mostrarLeaderboard(const Leaderboard& t);

std::string fechaActual();

#endif