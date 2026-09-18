// ejemplo 

#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "Presiona ENTER...\n";
    std::cin.get();

    // Dibujo del corazón
    std::cout << "         ******       ******     \n";
    std::cout << "       **********   **********   \n";
    std::cout << "     ************* ************* \n";
    std::cout << "     *************************** \n";
    std::cout << "      *************************  \n";
    std::cout << "        *********************    \n";
    std::cout << "          *****************      \n";
    std::cout << "            *************        \n";
    std::cout << "              *********          \n";
    std::cout << "                *****            \n";
    std::cout << "                  *              \n\n";

    std::cout << "Eres mi persona favorita en este mundo.\n";
    std::cout << "\033[31m♥ ¡Te amo mucho, amor de mi vida! ♥\033[0m\n";
    
    std::cin.get();
    return 0;
}
