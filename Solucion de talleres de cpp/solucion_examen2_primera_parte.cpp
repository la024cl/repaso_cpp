
// SIMULACIÓN PASO A PASO (EL DESBORDAMIENTO)
// El bucle do-while se ejecuta exactamente 3 veces. 
// Veamos qué pasa con los números en cada vuelta:

// === VUELTA 1 ===
// pesoLito empieza en 253.
// Le sumas 2: 253 + 2 = 255.
// Como 255 está dentro del rango (0 a 255), el programa imprime: 
// "Peso actual: 255"

// === VUELTA 2 ===
// pesoLito vale 255.
// Le sumas 2: 255 + 2 = 257.
// Aquí ocurre el desbordamiento: el valor 257 no cabe en 8 bits (unsigned char). 
// Al llegar al límite máximo (255), el valor "da la vuelta" y comienza desde 0.
// Matemáticamente funciona como un reloj (aritmética modular): 
// 255 + 1 = 0, y 0 + 1 = 1. Por lo tanto, pesoLito pasa a valer 1.
// El programa imprime: 
// "Peso actual: 1"

// === VUELTA 3 ===
// pesoLito vale 1.
// Le sumas 2: 1 + 2 = 3.
// Como 3 está en la zona segura (rango 0-255), la matemática es normal.
// El programa imprime: 
// "Peso actual: 3"

// EL RESULTADO EN CONSOLA
// Si ejecutas este código, la salida exacta será:
// Peso actual: 255
// Peso actual: 1
// Peso actual: 3


#include <iostream>
#include <string>
int main() {
unsigned char pesoLito = 253; // 1 byte, rango 0 a 255
int croquetasComidas = 0;
do {
pesoLito = pesoLito + 2; // cada croqueta pesa 2
croquetasComidas++;
std::string mensaje = "Peso actual: " + std::to_string(static_cast<int>(pesoLito));
std::cout << mensaje << "\n";
} while (croquetasComidas < 3);
return 0;
}