#ifndef BYTES_H
#define BYTES_H

#include <cstddef>
#include <cstdint>

void ponEntero(uint8_t destino[], size_t& i, uint32_t v, int n);

uint32_t leeEntero(const uint8_t origen[], size_t i, int n);

#endif
