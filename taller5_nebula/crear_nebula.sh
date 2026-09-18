#!/bin/bash
# crear_nebula.sh -- crea el proyecto del Taller 5 (Nebula FM) con la Fase 1.
# Uso:  bash crear_nebula.sh
# Cambia DESTINO si quieres el proyecto en otra carpeta.

DESTINO="$HOME/Escritorio/learncpp/repaso_cpp/taller5_nebula"

set -e
mkdir -p "$DESTINO/src" "$DESTINO/datos"
cd "$DESTINO"

cat > src/cancion.h <<'FIN_ARCHIVO'
// cancion.h -- el "molde" de una cancion y las declaraciones de las fases.
#ifndef CANCION_H
#define CANCION_H

#include <cstdint>

// Anchos fijos de cada campo (en bytes). Incluyen el '\0' del final del texto.
constexpr int LON_CODIGO  = 12;
constexpr int LON_TITULO  = 32;
constexpr int LON_ARTISTA = 20;

// Un registro binario de ancho fijo: SIEMPRE ocupa los mismos bytes.
// 12 + 32 + 20 + 4 = 68. Todos los tamanos son multiplo de 4, asi que el
// compilador no mete relleno escondido entre campos.
struct Cancion {
    char         codigo[LON_CODIGO];
    char         titulo[LON_TITULO];
    char         artista[LON_ARTISTA];
    std::int32_t duracion;              // en segundos
};

static_assert(sizeof(Cancion) == 68, "Cancion debe ocupar exactamente 68 bytes");

// fase: 1
int fase1();

#endif
FIN_ARCHIVO

cat > src/nebula.cpp <<'FIN_ARCHIVO'
// nebula.cpp -- punto de entrada. Recibe el numero de fase y ejecuta esa fase.
// (Provisional: cuando tengas el esqueleto oficial del profesor, se adapta.)
#include "cancion.h"

#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: " << argv[0] << " <fase 1-4>\n";
        return 1;
    }

    int fase = std::atoi(argv[1]);

    switch (fase) {
        case 1:
            return fase1();
        case 2:
        case 3:
        case 4:
            std::cerr << "La fase " << fase << " todavia no esta implementada.\n";
            return 1;
        default:
            std::cerr << "Fase invalida: " << argv[1] << " (debe ser 1, 2, 3 o 4)\n";
            return 1;
    }
}
FIN_ARCHIVO

cat > src/fase1.cpp <<'FIN_ARCHIVO'
// fase1.cpp -- Fase 1: catalogos de texto -> binario con campos de ancho fijo.
//
// Formato del archivo binario resultante:
//   [ 4 bytes: cuantas canciones hay ][ cancion 1 ][ cancion 2 ] ... (68 bytes c/u)
//
// Regla de oro: nada "a fuego". La cantidad de canciones se CUENTA mientras se
// lee; el programa sirve igual con 3 canciones que con 400.000.
// Ademas nunca se carga todo el catalogo en memoria: se lee una linea, se
// convierte, se escribe, y se olvida. Asi caben catalogos de cualquier tamano.

#include "cancion.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

namespace {

// Lee la siguiente linea que tenga algo escrito (salta vacias y solo-espacios).
// Tambien quita el '\r' que dejan los archivos hechos en Windows.
bool leerLineaNoVacia(std::istream& entrada, std::string& linea) {
    while (std::getline(entrada, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.find_first_not_of(" \t") != std::string::npos) return true;
    }
    return false;
}

// Copia un texto a un campo de ancho fijo: rellena de ceros y, si el texto no
// cabe, lo corta (dejando siempre el '\0' final). Devuelve true si tuvo que cortar.
bool copiarCampo(char* destino, std::size_t capacidad, const std::string& origen) {
    std::memset(destino, 0, capacidad);
    std::size_t n = origen.size();
    bool cortado = false;
    if (n > capacidad - 1) {
        n = capacidad - 1;
        cortado = true;
    }
    std::memcpy(destino, origen.data(), n);
    return cortado;
}

// Parte "COD;Titulo;Artista;213" en sus 4 pedazos y llena la Cancion.
// Devuelve false si la linea no tiene el formato esperado.
bool parsearLinea(const std::string& linea, Cancion& c) {
    std::size_t p1 = linea.find(';');
    if (p1 == std::string::npos) return false;
    std::size_t p2 = linea.find(';', p1 + 1);
    if (p2 == std::string::npos) return false;
    std::size_t p3 = linea.find(';', p2 + 1);
    if (p3 == std::string::npos) return false;

    std::string codigo  = linea.substr(0, p1);
    std::string titulo  = linea.substr(p1 + 1, p2 - p1 - 1);
    std::string artista = linea.substr(p2 + 1, p3 - p2 - 1);
    std::string durTxt  = linea.substr(p3 + 1);

    char* fin = nullptr;
    long dur = std::strtol(durTxt.c_str(), &fin, 10);
    if (fin == durTxt.c_str()) return false;  // no habia ningun numero

    std::memset(&c, 0, sizeof c);  // ceros en todo: el binario sale identico siempre
    bool cortado = false;
    cortado |= copiarCampo(c.codigo,  sizeof c.codigo,  codigo);
    cortado |= copiarCampo(c.titulo,  sizeof c.titulo,  titulo);
    cortado |= copiarCampo(c.artista, sizeof c.artista, artista);
    c.duracion = static_cast<std::int32_t>(dur);

    if (cortado) std::cerr << "Aviso: se corto un campo largo en la linea: " << linea << "\n";
    return true;
}

// Convierte un catalogo. Devuelve cuantas canciones escribio, o -1 si hubo error.
long convertirCatalogo(const std::string& rutaTxt, const std::string& rutaBin) {
    std::ifstream entrada(rutaTxt);
    if (!entrada) {
        std::cerr << "Error: no pude abrir " << rutaTxt << "\n";
        return -1;
    }
    std::ofstream salida(rutaBin, std::ios::binary);
    if (!salida) {
        std::cerr << "Error: no pude crear " << rutaBin << "\n";
        return -1;
    }

    // Reservamos 4 bytes para el contador; el valor real se conoce al final.
    std::uint32_t total = 0;
    salida.write(reinterpret_cast<const char*>(&total), sizeof total);

    std::string linea;
    while (leerLineaNoVacia(entrada, linea)) {
        Cancion c;
        if (!parsearLinea(linea, c)) {
            std::cerr << "Error: linea mal formada en " << rutaTxt << ": " << linea << "\n";
            return -1;
        }
        salida.write(reinterpret_cast<const char*>(&c), sizeof c);
        ++total;
    }

    // Volvemos al inicio y escribimos el contador verdadero.
    salida.seekp(0);
    salida.write(reinterpret_cast<const char*>(&total), sizeof total);

    if (!salida) {
        std::cerr << "Error: fallo al escribir " << rutaBin << "\n";
        return -1;
    }
    return static_cast<long>(total);
}

}  // namespace

// fase: 1
int fase1() {
    long a = convertirCatalogo("catalogo_a.txt", "catalogo_a.bin");
    long b = convertirCatalogo("catalogo_b.txt", "catalogo_b.bin");
    if (a < 0 || b < 0) return 1;

    std::cout << "Catalogo A: " << a << " canciones\n";
    std::cout << "Catalogo B: " << b << " canciones\n";
    return 0;
}
FIN_ARCHIVO

# Makefile (compila TODO src/*.cpp con comodin, con las reglas estrictas)
printf '%s\n' \
'CXX = g++' \
'CXXFLAGS = -std=c++17 -Wall -Wextra' \
'SRC = $(wildcard src/*.cpp)' \
'HDR = $(wildcard src/*.h)' \
'' \
'nebula: $(SRC) $(HDR)' \
$'\t$(CXX) $(CXXFLAGS) -o nebula $(SRC)' \
'' \
'correr: nebula' \
$'\trm -rf salida && mkdir salida && cp datos/* salida/' \
$'\tcd salida && echo "== fase 1 ==" && ../nebula 1' \
'' \
'limpiar:' \
$'\trm -rf nebula salida' \
'' \
'.PHONY: correr limpiar' > Makefile

# Datos de ejemplo (9 y 7 canciones) para probar
for i in 1 2 3 4 5 6 7 8 9; do echo "NEB-00$i;Cancion $i;Artista $i;$((150+i))"; done > datos/catalogo_a.txt
for i in 1 2 3 4 5 6 7; do echo "NEB-10$i;Tema $i;Grupo $i;$((200+i))"; done > datos/catalogo_b.txt

echo "Listo. Proyecto creado en: $DESTINO"
echo "Ahora ejecuta:  cd \"$DESTINO\" && make && make correr"
