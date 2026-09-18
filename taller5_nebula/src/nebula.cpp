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
