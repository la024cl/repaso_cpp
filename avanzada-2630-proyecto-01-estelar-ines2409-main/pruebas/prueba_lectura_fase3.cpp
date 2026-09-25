#include <fstream>  
// Sirve para el MANEJO DE ARCHIVOS (Lectura y Escritura).
// Proporciona clases como 'ifstream' (para leer datos desde un archivo de texto) 
// y 'ofstream' (para guardar datos en un archivo).

#include <iostream> 
// Sirve para la ENTRADA Y SALIDA ESTÁNDAR por consola.
// Permite mostrar mensajes en la pantalla usando 'std::cout' y recibir 
// datos ingresados por el usuario mediante el teclado usando 'std::cin'.

#include <sstream>  
// Sirve para el FLUJO DE CADENAS DE TEXTO (String Streams).
// Permite tratar un 'std::string' como si fuera un archivo o la consola. 
// Es ideal para "parsear" (extraer y convertir) números separados por espacios dentro de un texto.

#include <string>   
// Sirve para el MANEJO DE TEXTO dinámico.
// Proporciona la clase 'std::string', la cual permite almacenar, modificar, 
// concatenar y buscar cadenas de texto de forma mucho más fácil y segura que los arreglos de caracteres tradicionales (char[]).

#include <limits>   
// Sirve para conocer los LÍMITES NUMÉRICOS de los tipos de datos.
// Permite saber los valores máximos o mínimos que puede almacenar un 'int', 'float', etc. 
// En tu código se suele usar junto con 'std::cin.ignore()' para limpiar el búfer de entrada de la consola hasta su capacidad máxima.


const char CRISTAL = 'X'; // es una constante de un solo caracter osea que no se puede cambiar el valor de cristal
const char VACIO = '.';
const char CAPSULA = '#';

struct Puzzle {
    std::string nombre;         // Guarda el título o nombre del nivel actual (ej: "Nivel 1")
    int filas;                  // Almacena la cantidad de filas (el alto del tablero)
    int columnas;               // Almacena la cantidad de columnas (el ancho del tablero)
    
    char** tablero;             // Matriz dinámica de caracteres para dibujar el juego en tiempo real (guarda '.', 'X', '#')
    
    int* margenFilaRequerido;   // Arreglo con la cantidad OBJETIVO de elementos que debe tener cada fila para ganar
    int* margenColumnaRequerido;// Arreglo con la cantidad OBJETIVO de elementos que debe tener cada columna para ganar
    
    int* margenFilaActual;      // Arreglo que cuenta cuántos elementos ha colocado el jugador actualmente en cada fila
    int* margenColumnaActual;   // Arreglo que cuenta cuántos elementos ha colocado el jugador actualmente en cada columna
};


Puzzle crearPuzzle(int filas, int columnas) {
    Puzzle p;
    p.filas = filas;
    p.columnas = columnas;

    p.tablero = new char*[filas];
// La palabra "new" en programación significa "ir a la tienda a comprar memoria de la computadora". 
// Con esta línea, estás fabricando la estructura vertical. Es como si compraras 3 estantes, por el puntero se 
// se guarda espacio de memoria con estante 0,1,2 de los estantes largos 
// (uno para cada fila), pero todavía no les has puesto los cajones adentro.

    for (int f = 0; f < filas; f++) { // este por va pasando por cada uno de los estantes 0,1,2 y crea una fila de tres en vertical como una repisa
        p.tablero[f] = new char[columnas]; 
        // Al pasar por el estante 0, va a la tienda (new) y compra 4 cajones (las columnas) para 
        // encajarlos ahí. Luego va al estante 1 y hace lo mismo, y luego al estante 2. 
        // ¡Ahora ya tienes una cuadrícula real!

        for (int c = 0; c < columnas; c++) {
            // aqui va rellenado tanto en fila(estantes) como columna (cajones) y en los
            //cojones esta metiendo el puntico porque VACIO= '.'
            p.tablero[f][c] = VACIO;
        }
    }


 
 
 /*
 * ============================================================================
 * CONTROL DE REGLAS Y PUNTUACIÓN DEL PUZZLE
 * ============================================================================
 * Esta parte del código sirve específicamente para crear y limpiar el sistema 
 * de puntuación y reglas del juego. Su función principal es preparar las 
 * "hojas de control" que vigilarán si el jugador está cumpliendo con las 
 * condiciones del rompecabezas.
 * 
 * En términos generales, este bloque hace dos tareas fundamentales:
 * 
 * 1. Crea espacio para las pistas y el progreso:
 *    Reserva memoria para cuatro listas de números (dos para las filas y dos 
 *    para las columnas).
 *    - Las listas de 'Requerido' guardarán cuántas piezas debe tener cada fila 
 *      o columna para ganar el nivel.
 *    - Las listas de 'Actual' guardarán cuántas piezas ha colocado el jugador 
 *      en tiempo real.
 * 
 * 2. Limpia las listas desde cero:
 *    Utiliza los bucles 'for' para borrar cualquier dato viejo o basura de la 
 *    memoria de la computadora, asegurándose de que todas las casillas empiecen 
 *    valiendo exactamente 0.
 * ============================================================================
 */
 
    p.margenFilaRequerido = new int[filas]; // Aqui compro memoria para un fila (repisa)de tres
    // que es tipo entero y guardo los numeros 1,2,3 y es porque es entero y no puntero guarda numeros 
    p.margenFilaActual = new int[filas]; // Aqui compro memoria para un fila (repisa)de tres
    // que es tipo entero y guardo los numeros 1,2,3 y es porque es entero y no puntero guarda numeros 
    for (int f = 0; f < filas; f++) {
        p.margenFilaRequerido[f] = 0; // aqui dice que genera un arreglo vertical (estantes)
        p.margenFilaActual[f] = 0;// aqui dice que genera un arreglo vertical (estantes)
    }
    // Aquie es lo mismo pero es un arreglo horizontal (cajones)
    p.margenColumnaRequerido = new int[columnas];
    p.margenColumnaActual = new int[columnas];
    for (int c = 0; c < columnas; c++) {
        p.margenColumnaRequerido[c] = 0;
        p.margenColumnaActual[c] = 0;
    }

    return p;
}

/*
Esta función destruirPuzzle sirve para devolverle a la computadora toda la memoria RAM 
que le pediste prestada con la palabra new en la función crearPuzzle.
*/

// Se usa "Puzzle& p" con el símbolo '&' (referencia) para poder modificar 
// directamente el juego original y liberar su memoria de verdad.
void destruirPuzzle(Puzzle& p) {

    // Iniciamos un bucle que recorrerá el tablero fila por fila (de arriba a abajo)
    for (int f = 0; f < p.filas; f++) {
        
        // Borramos el arreglo de columnas (los cajones) que le pertenece a la fila actual 'f'.
        // Se usan corchetes '[]' porque estamos eliminando una lista completa de elementos.
        delete[] p.tablero[f];
    }

    // Una vez que todas las filas internas están vacías, destruimos el arreglo principal 
    // que sostenía las filas (la estructura exterior del tablero).
    delete[] p.tablero;

    // Liberamos la memoria de la lista que guardaba los objetivos numéricos de las filas.
    delete[] p.margenFilaRequerido;

    // Liberamos la memoria de la lista que contaba el progreso actual de las filas del jugador.
    delete[] p.margenFilaActual;

    // Liberamos la memoria de la lista que guardaba los objetivos numéricos de las columnas.
    delete[] p.margenColumnaRequerido;

    // Liberamos la memoria de la lista que contaba el progreso actual de las columnas del jugador.
    delete[] p.margenColumnaActual;
}


// Esta función devuelve un booleano (true si pudo leer una línea con éxito, false si llegó al final del archivo).
// Usa el símbolo '&' en "archivo" y "destino" para modificar el archivo real y guardar el texto directamente en tu variable.
bool leerLineaLimpia(std::ifstream& archivo, std::string& destino) {
    
    // Intenta leer una línea completa del archivo de texto y guardarla en la variable "destino".
    // El signo '!' significa "NO". Si NO se pudo leer nada (porque el archivo se terminó), entra al "if".
    if (!std::getline(archivo, destino)) {
        
        // Avisa al programa que ya no hay más texto que leer devolviendo un "falso".
        return false;
    }
    
    // Este "if" es un filtro de limpieza. Verifica dos cosas:
    // 1. Que la línea leída no esté vacía (!destino.empty())
    // 2. Que el último carácter de la línea sea un salto de línea oculto de Windows (destino.back() == '\r')
    if (!destino.empty() && destino.back() == '\r') {
        
        // Si el carácter molesto '\r' está ahí al final, lo borra por completo de la cadena de texto.
        // Esto evita que tus palabras o números tengan un espacio invisible que rompa el código.
        destino.pop_back();
    }
    
    // Si llegó hasta aquí, significa que la línea se leyó con éxito y está limpia. Devuelve "verdadero".
    return true;
}
/*
 * ============================================================================
 * EXPLICACIÓN DE `std::ifstream&` (Paso por Referencia de Archivos)
 * ============================================================================
 * El uso de std::ifstream& te permite darle acceso a una función para que lea 
 * un archivo de texto directamente, sin hacer copias innecesarias y manteniendo 
 * el control de en qué renglón va la lectura.
 *
 * 1. ¿Qué es std::ifstream? (El Tubo de Lectura)
 *    - La palabra viene de "input file stream" (Flujo de entrada de archivo).
 *    - Permite conectar tu código con un archivo real guardado en tu disco duro 
 *      (como nivel1.txt).
 *    - Funciona como un "tubo o manguera" por donde viajan los datos desde el 
 *      archivo hacia tu programa. Cada vez que extraes un dato o una línea, 
 *      el programa avanza por el archivo como si fuera una cinta.
 *
 * 2. ¿Qué hace el símbolo &? (Pasar por Referencia)
 *    - En C++, el símbolo & significa Referencia.
 *    - Sin el &: La computadora intentaría hacer una copia exacta de todo el 
 *      archivo y del tubo de lectura dentro de la función. En el caso de los 
 *      archivos, C++ prohíbe copiarlos porque causaría errores de sincronización 
 *      (la computadora no sabría cuál archivo avanzar).
 *    - Con el &: Le estás diciendo a la función: "No hagas una copia. Te paso 
 *      la dirección del tubo original que abrí en el main para que trabajes 
 *      directamente sobre él".
 * ============================================================================
 */

// Esta función recibe un archivo de texto ya abierto y devuelve un objeto "Puzzle" completamente lleno con los datos.
Puzzle leerPuzzle(std::ifstream& archivo) {
    
    // Crea una variable de texto para almacenar el nombre del nivel.
    std::string nombre;
    // Lee la primera línea del archivo (el título) y la limpia de caracteres invisibles (\r).
    leerLineaLimpia(archivo, nombre);

    // Crea una variable de texto para leer la línea que contiene el tamaño del tablero.
    std::string lineaAnchoAlto;
    // Lee la segunda línea del archivo (ej: "5 5").
    leerLineaLimpia(archivo, lineaAnchoAlto);
    
    // Convierte esa línea de texto en un flujo de datos (como si fuera una mini-consola) para poder extraer los números por separado.
    std::istringstream iss(lineaAnchoAlto);
    int ancho, alto;
    // Extrae el primer número y lo guarda en "ancho", y el segundo número en "alto".
    iss >> ancho >> alto;

    // Llama a tu función anterior "crearPuzzle" para que fabrique el tablero físico en la memoria con el tamaño correcto.
    Puzzle p = crearPuzzle(alto, ancho);
    // Le asigna el nombre que leímos al principio a la estructura del juego.
    p.nombre = nombre;

    // Primer robot (bucle): Recorre tantas veces como filas tenga el tablero para leer las pistas u objetivos de cada fila.
    for (int f = 0; f < alto; f++) {
        // Extrae directamente del archivo el número requerido para la fila actual 'f'.
        archivo >> p.margenFilaRequerido[f];
    }
    
    // Segundo robot (bucle): Recorre tantas veces como columnas tenga el tablero para leer las pistas u objetivos de cada columna.
    for (int c = 0; c < ancho; c++) {
        // Extrae directamente del archivo el número requerido para la columna actual 'c'.
        archivo >> p.margenColumnaRequerido[c];
    }

    // Esta línea es un "limpiador de saltos de línea". Al leer números directamente con '>>', el último "Enter" se queda atrapado en el archivo.
    // Esto le dice a la computadora: "Ignora y salta todo el texto que quede en esta línea hasta encontrar el siguiente renglón ('\n')".
    archivo.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Tercer robot (bucle exterior): Recorre el archivo renglón por renglón para empezar a dibujar el tablero real.
    for (int f = 0; f < alto; f++) {
        std::string filaTexto;
        // Lee la línea de texto que representa una fila completa del mapa del juego (ej: ". . X . #").
        leerLineaLimpia(archivo, filaTexto);
        
        // Cuarto robot (bucle interior): Pasa carácter por carácter dentro de la línea que acabamos de leer.
        for (int c = 0; c < ancho; c++) {
            // Guarda el carácter en la matriz dinámica. Usa "2 * c" porque en el archivo de texto los caracteres 
            // suelen venir separados por un espacio en blanco (0=primer char, 1=espacio, 2=segundo char, 3=espacio, etc.).
            p.tablero[f][c] = filaTexto[2 * c];
        }
    }

    // Al finalizar, devuelve la caja del Puzzle totalmente construida, con sus reglas cargadas y el mapa dibujado.
    return p;
}


// Esta función lee un archivo que contiene MUCHOS niveles juntos.
// Devuelve una lista (arreglo dinámico) de Puzzles y guarda cuántos encontró en "cantidadPuzzles".
Puzzle* leerTodosLosPuzzles(std::ifstream& archivo, int& cantidadPuzzles) {
    std::string linea;
    
    // Lee la primerísima línea del archivo, que debe ser el número total de acertijos guardados (ej: "3").
    leerLineaLimpia(archivo, linea);
    
    // "std::stoi" significa "String to Integer" (Convertir texto a entero). 
    // Transforma ese texto "3" en el número matemático 3 y lo guarda en la variable original del main.
    cantidadPuzzles = std::stoi(linea);

    // Va a la tienda de memoria (new) y compra espacio para almacenar una lista completa de Puzzles.
    // El tamaño de la lista depende del número que acabamos de leer.
    Puzzle* puzzles = new Puzzle[cantidadPuzzles];

    // Este robot (bucle) se repetirá tantas veces como niveles tenga el archivo.
    for (int i = 0; i < cantidadPuzzles; i++) {
        // En la casilla 'i' de la lista, guarda el puzzle individual que regrese la función "leerPuzzle".
        // Recuerda que "leerPuzzle" avanza el archivo automáticamente renglón por renglón.
        puzzles[i] = leerPuzzle(archivo);
    }

    // Devuelve la lista completa con todos los niveles ya cargados en la memoria RAM.
    return puzzles;
}

// Esta función se encarga de DIBUJAR el nivel en la pantalla de la consola.
// Usa "const" porque solo va a mirar el tablero para mostrarlo, promete no modificar nada por accidente.
void dibujarPuzzle(const Puzzle& p) {
    // Imprime el encabezado con el nombre del juego y sus dimensiones (ej: "Puzzle: Nivel 1 (5x5)").
    std::cout << "Puzzle: " << p.nombre << " (" << p.columnas << "x" << p.filas << ")\n";
    
    // El robot exterior recorre el tablero fila por fila (de arriba a abajo).
    for (int f = 0; f < p.filas; f++) {
        // El robot interior recorre cada columna de esa fila (de izquierda a derecha).
        for (int c = 0; c < p.columnas; c++) {
            // Imprime el carácter de la celda actual ('.', 'X' o '#') seguido de un espacio para que no se vea amontonado.
            std::cout << p.tablero[f][c] << " ";
        }
        // Al terminar de dibujar una fila completa, salta al siguiente renglón en la pantalla.
        std::cout << "\n";
    }
}

// El cerebro del programa: aquí es donde inicia y termina la ejecución de tu juego.
int main() {
    // Intenta abrir el archivo de texto que está dentro de la carpeta "datos" llamado "puzzles.txt".
    std::ifstream archivo("datos/puzzles.txt");

    // Si el archivo no existe, está mal escrito el nombre, o está en otra carpeta, entra aquí.
    if (!archivo) {
        // Muestra un mensaje de error en la consola.
        std::cout << "no se pudo abrir el archivo\n";
        // Termina el programa inmediatamente con código 1 (lo que significa que algo salió mal).
        return 1;
    }

    // Crea un contador en cero para saber cuántos rompecabezas vamos a cargar.
    int cantidadPuzzles = 0;
    
    // Llama a la función para cargar todos los niveles y guarda la lista resultante en el puntero "puzzles".
    Puzzle* puzzles = leerTodosLosPuzzles(archivo, cantidadPuzzles);

    // Avisa en la pantalla cuántos niveles se lograron cargar con éxito.
    std::cout << "se cargaron " << cantidadPuzzles << " puzzles\n\n";

    // Este robot pasa nivel por nivel en la lista para mostrarlos en pantalla.
    for (int i = 0; i < cantidadPuzzles; i++) {
        // Llama a la función que dibuja el mapa del nivel 'i'.
        dibujarPuzzle(puzzles[i]);
        // Deja un espacio en blanco entre un nivel y otro para que se vea ordenado.
        std::cout << "\n";
    }

    // --- BLOQUE DE LIMPIEZA OBLIGATORIO ---
    // Primero, pasamos por cada puzzle individual destruyendo sus matrices internas de caracteres y enteros.
    for (int i = 0; i < cantidadPuzzles; i++) {
        destruirPuzzle(puzzles[i]);
    }
    
    // Segundo, destruimos la lista general que contenía a los puzzles usando "delete[]".
    // ¡Listo! Ya no hay fugas de memoria y tu computadora te lo agradece.
    delete[] puzzles;

    // Cierra el flujo de lectura y desconecta el archivo de texto del programa.
    archivo.close();
    
    // Termina el programa con éxito (código 0).
    return 0;
}
