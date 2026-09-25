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
// Esta función dibuja el tablero en pantalla junto con las reglas y puntajes de filas y columnas.
// Usa "const" para garantizar que solo vamos a leer la información sin alterarla.
void dibujarPuzzle(const Puzzle& p) {
    
    // Imprime el encabezado principal con el nombre del nivel y sus dimensiones (ej: "Puzzle: Nivel 1 (5x5)").
    std::cout << "Puzzle: " << p.nombre << " (" << p.columnas << "x" << p.filas << ")\n";

    // El robot de las filas empieza a recorrer el tablero desde arriba hacia abajo.
    for (int f = 0; f < p.filas; f++) {
        
        // Para cada fila, el robot de las columnas dibuja las celdas de izquierda a derecha.
        for (int c = 0; c < p.columnas; c++) {
            // Muestra en la consola el carácter actual ('.', 'X' o '#') seguido de un espacio.
            std::cout << p.tablero[f][c] << " ";
        }
        
        // ¡Al terminar cada fila, imprimimos su marcador a la derecha!
        // Muestra en tiempo real: [Cuántas lleva puestas] / [Cuántas le pide el nivel] (ej: "2/3").
        std::cout << p.margenFilaActual[f] << "/" << p.margenFilaRequerido[f] << "\n";
    }

    // --- SECCIÓN DE MARCADORES PARA LAS COLUMNAS ---
    
    // Primer bucle para las columnas: se encarga de dibujar el "Progreso Actual" de cada columna.
    for (int c = 0; c < p.columnas; c++) {
        // Imprime cuántas piezas ha colocado el jugador en la columna 'c' actualmente, separadas por un espacio.
        std::cout << p.margenColumnaActual[c] << " ";
    }
    // Da un salto de línea para separar el renglón de "Actual" del renglón de "Requerido".
    std::cout << "\n";

    // Segundo bucle para las columnas: se encarga de dibujar los "Objetivos Requeridos" debajo del progreso.
    for (int c = 0; c < p.columnas; c++) {
        // Imprime cuántas piezas exige el nivel obligatoriamente para la columna 'c', separadas por un espacio.
        std::cout << p.margenColumnaRequerido[c] << " ";
    }
    // Salto de línea final para limpiar la pantalla y dejar todo listo para el siguiente texto.
    std::cout << "\n";
}

// Esta función vuelve a contar desde cero todas las cápsulas en el tablero.
// Usa "Puzzle& p" con '&' para modificar los marcadores "Actuales" del juego original de verdad.
void recalcularMargenesActuales(Puzzle& p) {
    
    // --- BLOQUE 1: CONTAR CÁPSULAS POR FILAS ---
    // El robot de las filas empieza a revisar el tablero renglón por renglón.
    for (int f = 0; f < p.filas; f++) {
        
        // Creamos un contador temporal en 0 para la fila actual 'f'.
        int contador = 0;
        
        // El robot de las columnas revisa cada celda de izquierda a derecha dentro de esa fila.
        for (int c = 0; c < p.columnas; c++) {
            
            // Si la celda que está mirando contiene una CAPSULA ('#')...
            if (p.tablero[f][c] == CAPSULA) {
                // ... le sumamos uno a nuestro contador temporal.
                contador = contador + 1;
            }
        }
        
        // Al terminar de revisar toda la fila, guardamos el total sumado en el marcador de la fila 'f'.
        p.margenFilaActual[f] = contador;
    }

    // --- BLOQUE 2: CONTAR CÁPSULAS POR COLUMNAS ---
    // El robot de las columnas empieza a revisar el tablero columna por columna.
    for (int c = 0; c < p.columnas; c++) {
        
        // Creamos otro contador temporal en 0 para la columna actual 'c'.
        int contador = 0;
        
        // El robot de las filas baja de arriba a abajo revisando únicamente las celdas de esa columna.
        for (int f = 0; f < p.filas; f++) {
            
            // Si encuentra una CAPSULA ('#') en esa celda vertical...
            if (p.tablero[f][c] == CAPSULA) {
                // ... la suma al contador de la columna.
                contador = contador + 1;
            }
        }
        
        // Al terminar de revisar de arriba a abajo, guardamos el total en el marcador de la columna 'c'.
        p.margenColumnaActual[c] = contador;
    }
}


// El cerebro del programa: aquí es donde inicia y termina la ejecución de tu juego.
// El cerebro y motor principal del programa. Aquí inicia la ejecución de tu juego.
int main() {
    // Abre el canal (manguera) de lectura hacia tu archivo de texto con los niveles en "datos/puzzles.txt".
    std::ifstream archivo("datos/puzzles.txt");

    // Filtro de seguridad: si el archivo no existe o el programa no lo encuentra, entra aquí.
    if (!archivo) {
        // Muestra un mensaje aclaratorio en la pantalla.
        std::cout << "no se pudo abrir el archivo\n";
        // Termina el programa inmediatamente con código de error 1.
        return 1;
    }

    // Declaramos en cero la variable que guardará la cantidad de niveles que tiene el archivo.
    int cantidadPuzzles = 0;
    
    // Llama a la función que va a la memoria a apartar espacio y carga todos los niveles juntos en una lista.
    Puzzle* puzzles = leerTodosLosPuzzles(archivo, cantidadPuzzles);

    // --- SECCIÓN DE PRUEBA EXPERIMENTAL A MANO ---
    
    // Accedemos al primer puzzle de la lista (puzzles[0]), entramos a su tablero en la fila 0, columna 1 
    // y le asignamos directamente el carácter de la CAPSULA ('#').
    // Nota de novato: En programación los índices empiezan en 0, por lo que fila 0 es la primera y columna 1 es la segunda.
    puzzles[0].tablero[0][1] = CAPSULA; 

    // Como acabamos de alterar el tablero a la fuerza, llamamos a la función contadora.
    // Esta función revisa el tablero modificado de "puzzles[0]" y actualiza todos los marcadores en tiempo real.
    recalcularMargenesActuales(puzzles[0]);

    // Dibujamos el primer nivel en la pantalla para comprobar visualmente si la cápsula apareció 
    // y si los marcadores cambiaron a 1 en esa fila y esa columna.
    dibujarPuzzle(puzzles[0]);

    // --- BLOQUE DE LIMPIEZA OBLIGATORIO DE MEMORIA RAM ---
    
    // Este bucle pasa nivel por nivel liberando las matrices de caracteres y enteros internas.
    for (int i = 0; i < cantidadPuzzles; i++) {
        destruirPuzzle(puzzles[i]);
    }
    
    // Borramos de la memoria RAM la lista general que agrupaba a todos los puzzles.
    delete[] puzzles;

    // Cerramos el archivo de texto de forma segura para liberar recursos del sistema operativo.
    archivo.close();
    
    // Finaliza el programa con éxito absoluto (código 0).
    return 0;
}
