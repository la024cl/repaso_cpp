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
