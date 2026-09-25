#include "bytes.h"

void ponEntero(uint8_t destino[], size_t& i, uint32_t v, int n) {
    for (int k = 0; k < n; k++) {
        destino[i] = (uint8_t)((v >> (8 * k)) & 0xFF);
        i++;
    }
}

uint32_t leeEntero(const uint8_t origen[], size_t i, int n) {
    uint32_t v = 0;
    for (int k = 0; k < n; k++) {
        v |= (uint32_t)origen[i + k] << (8 * k);
    }
    return v;
}
