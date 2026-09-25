// §9.3 — Usamos IA, declarada con bloques "AI Usage for:" donde corresponde.
//
// Colonizacion Estelar: Capsulas y Cristales

// ============================================================
// INCLUDES: le decimos al compilador qué herramientas vamos a usar
// ============================================================

// <fstream> nos da std::ifstream, para LEER archivos (aquí, el archivo de puzzles)
#include <fstream>
// <iostream> nos da std::cout, para IMPRIMIR en pantalla
#include <iostream>
// <sstream> nos da std::istringstream, para "leer" números desde un texto que ya tenemos
#include <sstream>
// <string> nos da std::string, el tipo de texto de C++
#include <string>

// Con comillas "" se incluyen los archivos propios del proyecto (los que escribimos nosotros)
// Leaderboard.h: struct Leaderboard y funciones cargar/guardar/agregarMarca/mostrar
#include "Leaderboard.h"
// Puzzle.h: struct Puzzle y funciones para leer, dibujar y jugar puzzles
#include "Puzzle.h"

// Módulo Principal — pareja Canabal/Rodriguez

// ============================================================
// CONSTANTE GLOBAL
// ============================================================

// Nombre del archivo binario donde se guarda el leaderboard.
// "const" significa que su valor no cambia nunca mientras corre el programa.
// Lo dejamos en una sola constante para no repetir el texto "leaderboard.bin" por todo el código.
const std::string ARCHIVO_TABLA = "leaderboard.bin";

// ============================================================
// FUNCIÓN menu(): imprime las opciones
// ============================================================

// criterio de la rubrica: 🎮 imprime el menú principal
// "static" significa que esta función solo se puede usar dentro de este archivo (main.cpp).
// "void" significa que no devuelve ningún valor, solo hace algo (imprimir).
static void menu() {
    // std::cout imprime en pantalla. El operador << va "enchufando" cada pedazo de texto.
    // "\n" es un salto de línea. Al inicio deja una línea en blanco para separar del menú anterior.
    std::cout << "\n=== COLONIZACION ESTELAR: CAPSULAS Y CRISTALES ===\n"
              << "1) Cargar puzzles desde un archivo\n"
              << "2) Jugar una partida\n"
              << "3) Ver el leaderboard galactico\n"
              << "4) Salir\n";
}

// ============================================================
// FUNCIÓN liberarPuzzles(): devuelve la memoria de los puzzles
// ============================================================

// Recibe el arreglo de puzzles (un puntero al primero) y cuántos hay.
// Puzzle* significa "dirección de memoria donde empieza el arreglo de puzzles".
static void liberarPuzzles(Puzzle* puzzles, int cantidad) {
    // Recorre cada puzzle: i va de 0 hasta cantidad-1
    for (int i = 0; i < cantidad; i++) {
        // Cada puzzle tiene su propia memoria pedida con new[] (tablero y márgenes).
        // destruirPuzzle la devuelve con delete[].
        destruirPuzzle(puzzles[i]);
    }
    // Ahora se devuelve el arreglo que contiene a todos los puzzles.
    // Se usa delete[] (con corchetes) porque fue pedido con new[].
    delete[] puzzles;
}

// AI Usage for: conectar el leaderboard en main (carga al inicio, guardado al ganar, opción 3 y liberación)
// Herramienta: Claude
// Prompt: "estoy en la fase 8, ayudame a actualizar main y hacer esto En `Leaderboard.cpp` faltan por completar el encabezado de "AI Usage" (Prompt y Qué corregí) y los apellidos de la pareja en los comentarios." Después: "dame el codigo complto de main actualizado"
// Qué corregí: <completa tú: qué cambiaste o comprobaste y cómo lo supiste>

// ============================================================
// FUNCIÓN main(): aquí empieza el programa
// ============================================================

int main() {
    // ---------- Variables principales ----------

    // Puntero al arreglo de puzzles. nullptr = "todavía no apunta a nada".
    // Sirve para saber que no hay puzzles cargados aún.
    Puzzle* puzzles = nullptr;

    // Cuántos puzzles hay en el arreglo. Empieza en 0.
    int cantidadPuzzles = 0;

    // Bandera (true/false) que recuerda si ya se cargó un archivo de puzzles.
    // Sirve para no usar puzzles que no existen y para saber si hay que liberar memoria.
    bool hayPuzzlesCargados = false;

    // ---------- Cargar el leaderboard al arrancar ----------

    // el leaderboard se carga una sola vez, al arrancar, se haya jugado o no
    // Creamos un leaderboard vacío (0 bloques, sin memoria pedida todavía).
    Leaderboard tabla = crearLeaderboardVacio();

    // Intentamos leer leaderboard.bin. La función devuelve un texto que dice qué pasó:
    // "correcta", "archivo nuevo", "firma incorrecta", "version N desconocida" o "truncado".
    std::string diagnostico = cargarLeaderboard(tabla, ARCHIVO_TABLA);

    // Imprimimos ese diagnóstico. El calificador busca justo esta línea: tabla=...
    std::cout << "tabla=" << diagnostico << "\n";

    // ---------- Ciclo principal del menú ----------

    // Aquí guardaremos lo que escriba el usuario en cada pregunta
    std::string linea;

    // while (true) es un ciclo "infinito": se repite hasta que le hagamos "break".
    while (true) {
        // Dibuja el menú de opciones
        menu();

        // Pide una línea al usuario con el símbolo "> ".
        // pedirLinea devuelve false si la entrada se cerró (por ejemplo, se acabó el guion
        // que le pasan al programa). Entonces "break" sale del while y el programa termina limpio.
        if (!pedirLinea("> ", linea)) {
            break;
        }

        // ============ OPCIÓN 1: cargar puzzles desde un archivo ============
        if (linea == "1") {
            // Pedimos la ruta del archivo. Reutilizamos la variable "linea"
            // (ya no necesitamos el "1", ahora guardará la ruta).
            if (!pedirLinea("archivo> ", linea)) {
                break;  // se cerró la entrada: salimos del programa
            }

            // Abrimos el archivo para lectura. "archivo" es el objeto que representa ese archivo.
            std::ifstream archivo(linea);

            // "!archivo" es true si el archivo NO se pudo abrir (no existe, ruta mal escrita...)
            if (!archivo) {
                // Avisamos, pero NO cerramos el programa: vuelve al menú
                std::cout << "no se pudo abrir el archivo\n";
            } else {
                // Si ya había puzzles cargados de antes, hay que devolver su memoria
                // ANTES de cargar los nuevos; si no, se perdería (fuga de memoria).
                if (hayPuzzlesCargados) {
                    liberarPuzzles(puzzles, cantidadPuzzles);
                    puzzles = nullptr;           // el puntero ya no apunta a nada válido
                    hayPuzzlesCargados = false;  // ya no hay puzzles cargados
                }

                // Lee TODOS los puzzles del archivo. Devuelve el arreglo pedido con new[]
                // y deja en cantidadPuzzles cuántos leyó (se pasa por referencia, por eso cambia).
                puzzles = leerTodosLosPuzzles(archivo, cantidadPuzzles);
                hayPuzzlesCargados = true;  // ahora sí hay puzzles

                // Línea que lee el calificador: cuántos se cargaron
                std::cout << "cargados=" << cantidadPuzzles << "\n";

                // Una línea por cada puzzle: nombre|ancho|alto|cristales
                // columnas = ancho del tablero, filas = alto del tablero
                for (int i = 0; i < cantidadPuzzles; i++) {
                    std::cout << "puzzle=" << puzzles[i].nombre << "|"
                              << puzzles[i].columnas << "|"
                              << puzzles[i].filas << "|"
                              << contarCristales(puzzles[i]) << "\n";
                }
            }

        // ============ OPCIÓN 2: jugar una partida ============
        } else if (linea == "2") {
            // Sin puzzles cargados no se puede jugar: avisamos y volvemos al menú
            if (!hayPuzzlesCargados) {
                std::cout << "error=no hay puzzles cargados\n";
            } else {
                // Lista numerada de puzzles (mostramos i+1 para que el usuario cuente desde 1,
                // aunque el arreglo empieza en la posición 0)
                for (int i = 0; i < cantidadPuzzles; i++) {
                    std::cout << (i + 1) << ") " << puzzles[i].nombre << "\n";
                }

                // Pedimos el número del puzzle elegido
                std::string entrada;
                if (!pedirLinea("puzzle> ", entrada)) break;  // entrada cerrada: salir

                // istringstream nos deja "leer" un número desde el texto que escribió el usuario
                std::istringstream iss(entrada);
                int numero = 0;

                // Es un error si: no se pudo leer un número (!(iss >> numero)),
                // o es menor que 1, o es mayor que la cantidad de puzzles.
                if (!(iss >> numero) || numero < 1 || numero > cantidadPuzzles) {
                    std::cout << "error=puzzle fuera de rango\n";
                } else {
                    // "Puzzle& p" es una REFERENCIA: p es otro nombre para el mismo puzzle
                    // del arreglo (no una copia). Así los cambios que se hagan quedan guardados.
                    // Restamos 1 porque el arreglo empieza en 0.
                    Puzzle& p = puzzles[numero - 1];

                    // jugarPartida devuelve true si el jugador GANÓ,
                    // y false si pausó (P) o se cerró la entrada.
                    if (jugarPartida(p)) {
                        // Pantalla de victoria: tablero final, línea estado=ganado y mensaje
                        dibujarPuzzle(p);
                        imprimirEstado(p, "ganado");
                        mostrarVictoria(p);

                        // Pedimos el nombre del jugador (línea entera, espacios incluidos)
                        std::string nombreJugador;
                        if (!pedirLinea("nombre> ", nombreJugador)) break;

                        // El formato binario reserva 20 bytes para el nombre: si es más largo, se corta
                        if (nombreJugador.size() > 20) nombreJugador.resize(20);

                        // el puntaje se calcula ANTES de reiniciar el puzzle
                        // (si reiniciáramos primero, las cápsulas desaparecerían y el puntaje saldría mal)
                        // Agrega la marca en memoria: puzzle, jugador, puntaje y fecha de hoy
                        agregarMarca(tabla, p.nombre, nombreJugador, calcularPuntaje(p), fechaActual());

                        // Escribe TODO el leaderboard en leaderboard.bin. Devuelve true si salió bien
                        if (guardarLeaderboard(tabla, ARCHIVO_TABLA)) {
                            std::cout << "guardado=" << ARCHIVO_TABLA << "\n";
                        } else {
                            std::cout << "error=no se pudo guardar el leaderboard\n";
                        }

                        // Deja el puzzle limpio (sin cápsulas, turnos e inválidas en 0)
                        // para poder volver a jugarlo
                        reiniciarPuzzle(p);
                    }
                }
            }

        // ============ OPCIÓN 3: ver el leaderboard ============
        } else if (linea == "3") {
            // Muestra lo que ya está en memoria (se cargó al arrancar y se actualiza al ganar)
            mostrarLeaderboard(tabla);

        // ============ OPCIÓN 4: salir ============
        } else if (linea == "4") {
            std::cout << "hasta la proxima\n";
            break;  // sale del while y pasa a la limpieza final

        // ============ CUALQUIER OTRA COSA ============
        } else {
            std::cout << "error=opcion desconocida\n";
        }
    }  // fin del while: aquí vuelve al inicio y muestra el menú otra vez

    // ---------- Limpieza final: devolver toda la memoria pedida ----------

    // Si hay puzzles cargados, se devuelve su memoria
    if (hayPuzzlesCargados) {
        liberarPuzzles(puzzles, cantidadPuzzles);
    }

    // Se devuelve la memoria del leaderboard (bloques y marcas pedidos con new[])
    destruirLeaderboard(tabla);

    // 0 significa "el programa terminó bien"
    return 0;
}