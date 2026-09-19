#include <iostream>
#include <string>

int main() {
    unsigned char peso = 250;   // peso de Lito, unsigned char inicia en 250
    int vueltas = 0;            // variable contadora

    do {
        peso += 3;               // suma 3 al peso, puede provocar overflow

        int pesoInt = static_cast<int>(peso);          // convierte a int
        std::string mensaje = "Vuelta " + std::to_string(vueltas + 1) +
                               ", peso: " + std::to_string(pesoInt);

        std::cout << mensaje << std::endl;

        vueltas++;                // se actualiza dentro del ciclo
    } while (vueltas < 5);

    return 0;
}