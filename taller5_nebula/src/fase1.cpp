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
// En 'segundos' deja la suma de las duraciones de todas las canciones.
long convertirCatalogo(const std::string& rutaTxt, const std::string& rutaBin,
                       long long& segundos) {
    segundos = 0;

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
        segundos += c.duracion;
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
    long long segA = 0, segB = 0;
    long a = convertirCatalogo("catalogo_a.txt", "catalogo_a.bin", segA);
    long b = convertirCatalogo("catalogo_b.txt", "catalogo_b.bin", segB);
    if (a < 0 || b < 0) return 1;

    std::cout << "Catalogo A: " << a << " canciones\n";
    std::cout << "Catalogo B: " << b << " canciones\n";
    std::cout << "Duracion total del catalogo A: " << segA << " segundos\n";
    std::cout << "Duracion total del catalogo B: " << segB << " segundos\n";
    return 0;
}