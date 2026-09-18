# Conceptos basicos

¿Qué es un programa en C++?
Un programa es un conjunto de instrucciones escritas en C++ que el computador ejecuta en orden.
Elementos mínimos que debes entender:
* Archivo fuente: archivo de texto con extensión .cpp que contiene el código.
* Compilador: programa que traduce tu código a lenguaje de máquina (ej. g++).
* Ejecutable: archivo resultante que el sistema puede ejecutar.

## Estructura

#include <iostream> : Incluye la librería estándar de entrada/salida (para usar std::cout, std::cin, etc.).

int main() : Es el punto de entrada del programa. Todo programa C++ debe tener exactamente un main.

{ ... } : Delimitan un bloque de código (instrucciones que van juntas).

; : Termina cada instrucción. Olvidarlo es el error más común.

return 0; : Indica que el programa terminó correctamente. El 0 significa “sin errores”.

## Namespace
¿Qué es un namespace?
Un namespace (espacio de nombres) es como un “apellido” para los nombres del código. Sirve para evitar choques entre nombres iguales de diferentes librerías.

## Variable

¿Qué es una variable?
Una variable es un espacio en memoria con un nombre, donde guardas un valor que puede cambiar durante la ejecución.
Cada variable tiene un tipo, que determina:
- Qué clase de valores puede guardar.
- Cuánta memoria ocupa.
- Qué operaciones puedes hacer con ella.

## Tipos de datos 

* bool - Valores lógicos: true o false.
* char - Un carácter (letra, dígito, símbolo), normalmente 1 byte.
* int - Números enteros (sin decimales), positivos y negativos. Típicamente 4 bytes.
* float- Números decimales de precisión simple (punto flotante), típicamente 4 bytes.
* double - Números decimales de precisión doble, típicamente 8 bytes (más precisión que float).

## Modificadores de tipo
Los modificadores ajustan el rango o tamaño de un tipo base.
Principales:
signed / unsigned
- signed: permite negativos (es el comportamiento por defecto en int).
- unsigned: solo valores ≥ 0; “ganas” rango positivo al no reservar bits para el signo.

short / long
- short: igual o menos bytes que el tipo base.
- long: igual o más bytes que el tipo base.

## sizeof y límites de los tipos
sizeof: Operador que devuelve cuántos bytes ocupa un tipo o variable en memoria.
Límites y overflow: Cada tipo tiene un rango de valores que puede representar. Si intentas guardar un valor fuera de ese rango, ocurre overflow (desbordamiento).
Ejemplo conceptual:
unsigned char (1 byte) va de 0 a 255.
Si haces 255 + 1, el valor “da la vuelta” a 0.

## Conversión de tipos (casting)
Conversión implícita: El compilador la hace automáticamente cuando es “seguro” o cuando mezcla tipos en una expresión.

Conversión explícita (casting): Tú indicas claramente que quieres convertir. En C++ moderno se usa static_cast

## Texto y números (string, stoi, stod, to_string)
std::string
Tipo para manejar texto (cadenas de caracteres).

- De texto a número
Funciones de la librería estándar:
std::stoi → string to int
std::stod → string to double

## Control de flujo: condicionales
if / else if / else: Permiten tomar decisiones según condiciones.
switch: Útil para comparar una variable contra varios valores fijos (constantes).


