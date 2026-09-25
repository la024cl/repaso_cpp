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

    int invalidas;
    int turnos;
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
    p.invalidas = 0;
    p.turnos = 0;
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



/*
==================================================================================
  _                    _      _              _                  _           
 | |                  (_)    (_)            | |                | |          
 | |     ___   __ _  _ _  ___ _  ___      __| | ___   __ _ _ __(_) ___  ___  
 | |    / _ \ / _` || | |/ __| |/ __|    / _` |/ _ \ / _` | '__| |/ _ \/ __| 
 | |___| (_) | (_| || | | (__| | (__    | (_| | (_) | (_| | |  | |  __/\__ \ 
 |______\___/ \__, || |_|\___|_|\___|    \__,_|\___/ \__, |_|  |_|\___||___/ 
               __/ |  / |                             __/ |                  
              |___/  |_/                             |___/                   
==================================================================================
*/



// El cerebro del programa: aquí es donde inicia y termina la ejecución de tu juego.
// El cerebro y motor principal del programa. Aquí inicia la ejecución de tu juego.

// Esta función devuelve un booleano (true si la coordenada existe dentro del tablero, false si se sale de los bordes).
// Usa "const" porque solo revisa los límites de las dimensiones del rompecabezas sin alterarlos.
bool posicionValida(const Puzzle& p, int fila, int columna) {
    
    // Evalúa cuatro condiciones matemáticas obligatorias al mismo tiempo usando el operador "&&" (Y lógico):
    // 1. "fila >= 0"       -> La fila no puede ser negativa (ej: evita la fila -1).
    // 2. "fila < p.filas"  -> La fila debe ser menor que el alto total (ej: en un tablero de 5 filas, la última es la 4).
    // 3. "columna >= 0"    -> La columna no puede ser negativa (ej: evita la columna -1).
    // 4. "columna < p.columnas" -> La columna debe ser menor que el ancho total del tablero.
    return fila >= 0 && fila < p.filas && columna >= 0 && columna < p.columnas;
}

/*
 ==============================================================================
 EXPLICACIÓN DEL EJEMPLO: contarCapsulasVecinas8(p, 1, 1)
 ==============================================================================
 
 El Tablero de Ejemplo:
 Supongamos que el juego está en este estado (donde # es una cápsula y . es vacío):
 
           Col 0    Col 1    Col 2
 Fila 0:     #        .        #
 Fila 1:     .       [O]       #    <-- Tú estás en la celda del centro (Fila 1, Columna 1)
 Fila 2:     .        .        .
 
 Llamamos a la función apuntando al centro: contarCapsulasVecinas8(p, 1, 1);
 Tu fila original es 1.
 Tu columna original es 1.
 El contador empieza en 0.
 
 La caminata del radar (Paso a Paso):
 Los dos bucles for combinan sus valores para revisar las 9 celdas de la zona (la tuya y las 8 de alrededor). 
 Vamos a ver qué pasa en cada combinación de df (Diferencia de Fila) y dc (Diferencia de Columna):
 
 1. Fila de arriba (df = -1)
    - dc = -1 (Arriba-Izquierda):
      Nueva coordenada: filaVecina = 1 + (-1) = 0, columnaVecina = 1 + (-1) = 0.
      ¿Qué hay ahí? Hay un # (Cápsula).
      Resultado: Entra al if. El contador sube a 1.
    - dc = 0 (Arriba-Centro):
      Nueva coordenada: filaVecina = 0, columnaVecina = 1.
      ¿Qué hay ahí? Hay un .
      Resultado: No entra al if. El contador sigue en 1.
    - dc = 1 (Arriba-Derecha):
      Nueva coordenada: filaVecina = 0, columnaVecina = 2.
      ¿Qué hay ahí? Hay un #.
      Resultado: Entra al if. El contador sube a 2.
 
 2. Tu misma fila (df = 0)
    - dc = -1 (Centro-Izquierda):
      Nueva coordenada: filaVecina = 1, columnaVecina = 0.
      ¿Qué hay ahí? Hay un .
      Resultado: No entra al if. El contador sigue en 2.
    - dc = 0 (Tu propia celda):
      Aquí se cumple que df == 0 && dc == 0.
      Resultado: Se activa el continue. El programa se salta esta celda inmediatamente y no se cuenta a sí mismo. El contador sigue en 2.
    - dc = 1 (Centro-Derecha):
      Nueva coordenada: filaVecina = 1, columnaVecina = 2.
      ¿Qué hay ahí? Hay un #.
      Resultado: Entra al if. El contador sube a 3.
 
 3. Fila de abajo (df = 1)
    - dc = -1, dc = 0, dc = 1 (Toda la fila inferior):
      Coordenadas: fila 2, columnas 0, 1 y 2.
      Toda la fila 2 tiene puntitos . (vacíos).
      Resultado: Ninguna celda cumple la condición de tener una cápsula. El contador se queda congelado en 3.
 
 Resultado Final:
 Los bucles terminan de dar todas sus vueltas. La función llega a la última línea:
 
     return contador;
 
 Y le devuelve al juego el número 3. El programa ahora sabe con total certeza que la celda central
 tiene exactamente 3 cápsulas rodeándola (las dos de arriba en las esquinas y la que tiene justo a su derecha).
 ==============================================================================
 */
// Esta función cuenta cuántas cápsulas hay alrededor en 4 direcciones (en forma de cruz).
// Usa "const" porque solo mira el tablero para contar y promete no modificar nada.
int contarCapsulasVecinas4(const Puzzle& p, int fila, int columna) {
    // Iniciamos nuestro contador local en 0.
    int contador = 0;
    
    // --- REVISAR ARRIBA ---
    // Si la casilla de arriba existe y tiene una cápsula, sumamos 1 al contador usando "contador++".
    if (posicionValida(p, fila - 1, columna) && p.tablero[fila - 1][columna] == CAPSULA) contador++;
    
    // --- REVISAR ABAJO ---
    // Si la casilla de abajo existe y tiene una cápsula, sumamos 1 al contador.
    if (posicionValida(p, fila + 1, columna) && p.tablero[fila + 1][columna] == CAPSULA) contador++;
    
    // --- REVISAR IZQUIERDA ---
    // Si la casilla de la izquierda existe y tiene una cápsula, sumamos 1 al contador.
    if (posicionValida(p, fila, columna - 1) && p.tablero[fila][columna - 1] == CAPSULA) contador++;
    
    // --- REVISAR DERECHA ---
    // Si la casilla de la derecha existe y tiene una cápsula, sumamos 1 al contador.
    if (posicionValida(p, fila, columna + 1) && p.tablero[fila][columna + 1] == CAPSULA) contador++;
    
    // Devuelve el total de vecinos en cruz encontrados.
    return contador;
}



// Esta función devuelve un booleano (true si el cristal está activado, false si está desactivado).
// Usa "const" porque solo examina el estado actual del tablero sin realizar modificaciones.
bool cristalActivado(const Puzzle& p, int fila, int columna) {
    
    // 1. Llama a la función "contarCapsulasVecinas4" para revisar los 4 lados de la coordenada (arriba, abajo, izquierda, derecha).
    // 2. Compara el resultado con el número 1 usando el operador de igualdad "==".
    // 3. Si el total de vecinos es EXACTAMENTE 1, la condición se cumple y devuelve "true" (cristal activado).
    //    Si el total es diferente (0, 2, 3 o 4), la condición falla y devuelve "false".
    return contarCapsulasVecinas4(p, fila, columna) == 1;
}

/*
 ==============================================================================
 EXPLICACIÓN DEL EJEMPLO: contarCapsulasVecinas8(p, 1, 1)
 ==============================================================================
 
 El Tablero de Ejemplo:
 Supongamos que el juego está en este estado (donde # es una cápsula y . es vacío):
 
           Col 0    Col 1    Col 2
 Fila 0:     #        .        #
 Fila 1:     .       [O]       #    <-- Tú estás en la celda del centro (Fila 1, Columna 1)
 Fila 2:     .        .        .
 
 Llamamos a la función apuntando al centro: contarCapsulasVecinas8(p, 1, 1);
 Tu fila original es 1.
 Tu columna original es 1.
 El contador empieza en 0.
 
 La caminata del radar (Paso a Paso):
 Los dos bucles for combinan sus valores para revisar las 9 celdas de la zona (la tuya y las 8 de alrededor). 
 Vamos a ver qué pasa en cada combinación de df (Diferencia de Fila) y dc (Diferencia de Columna):
 
 1. Fila de arriba (df = -1)
    - dc = -1 (Arriba-Izquierda):
      Nueva coordenada: filaVecina = 1 + (-1) = 0, columnaVecina = 1 + (-1) = 0.
      ¿Qué hay ahí? Hay un # (Cápsula).
      Resultado: Entra al if. El contador sube a 1.
    - dc = 0 (Arriba-Centro):
      Nueva coordenada: filaVecina = 0, columnaVecina = 1.
      ¿Qué hay ahí? Hay un .
      Resultado: No entra al if. El contador sigue en 1.
    - dc = 1 (Arriba-Derecha):
      Nueva coordenada: filaVecina = 0, columnaVecina = 2.
      ¿Qué hay ahí? Hay un #.
      Resultado: Entra al if. El contador sube a 2.
 
 2. Tu misma fila (df = 0)
    - dc = -1 (Centro-Izquierda):
      Nueva coordenada: filaVecina = 1, columnaVecina = 0.
      ¿Qué hay ahí? Hay un .
      Resultado: No entra al if. El contador sigue en 2.
    - dc = 0 (Tu propia celda):
      Aquí se cumple que df == 0 && dc == 0.
      Resultado: Se activa el continue. El programa se salta esta celda inmediatamente y no se cuenta a sí mismo. El contador sigue en 2.
    - dc = 1 (Centro-Derecha):
      Nueva coordenada: filaVecina = 1, columnaVecina = 2.
      ¿Qué hay ahí? Hay un #.
      Resultado: Entra al if. El contador sube a 3.
 
 3. Fila de abajo (df = 1)
    - dc = -1, dc = 0, dc = 1 (Toda la fila inferior):
      Coordenadas: fila 2, columnas 0, 1 y 2.
      Toda la fila 2 tiene puntitos . (vacíos).
      Resultado: Ninguna celda cumple la condición de tener una cápsula. El contador se queda congelado en 3.
 
 Resultado Final:
 Los bucles terminan de dar todas sus vueltas. La función llega a la última línea:
 
     return contador;
 
 Y le devuelve al juego el número 3. El programa ahora sabe con total certeza que la celda central
 tiene exactamente 3 cápsulas rodeándola (las dos de arriba en las esquinas y la que tiene justo a su derecha).
 ==============================================================================
 */

// Esta función cuenta cuántas cápsulas hay alrededor en las 8 direcciones posibles (incluyendo diagonales).
// Usa "const" porque solo revisa el tablero para contar, sin cambiar el valor de ninguna celda.
int contarCapsulasVecinas8(const Puzzle& p, int fila, int columna) {
    // Iniciamos nuestro acumulador de cápsulas vecinas en 0.
    int contador = 0;

    // Bucle exterior: Controla la diferencia de fila, yendo desde -1 (arriba) hasta 1 (abajo).
    for (int df = -1; df <= 1; df++) {
        
        // Bucle interior: Controla la diferencia de columna, yendo desde -1 (izquierda) hasta 1 (derecha).
        for (int dc = -1; dc <= 1; dc++) {
            
            // Si ambas diferencias son 0, significa que es la celda del jugador.
            // "continue" se salta esta vuelta del bucle para no contarse a sí mismo como vecino.
            if (df == 0 && dc == 0) continue;

            // Calcula de forma corta las coordenadas de la casilla vecina a evaluar.
            int fv = fila + df; // fv = fila vecina
            int cv = columna + dc; // cv = columna vecina

            // Filtro de control:
            // 1. "posicionValida" cuida que las coordenadas calculadas no se salgan de los bordes del mapa.
            // 2. Evaluamos si esa celda vecina en particular contiene una CAPSULA ('#').
            if (posicionValida(p, fv, cv) && p.tablero[fv][cv] == CAPSULA) {
                // Si todo es verdad, sumamos 1 al total usando el atajo rápido "++".
                contador++;
            }
        }
    }

    // Devuelve la suma total de las cápsulas encontradas en el perímetro de 3x3.
    return contador;
}
// Esta función devuelve un booleano (true si todos los marcadores coinciden, false si falta algo).
// Usa "const" porque solo compara los números de las listas sin alterar los puntajes del juego.
// Esta función evalúa si los conteos de cápsulas actuales coinciden perfectamente con los requeridos.
// Utiliza "const" porque solo leerá los arreglos numéricos sin realizar ninguna modificación.
bool margenesCorrectos(const Puzzle& p) {
    
    // --- EVALUACIÓN DE LAS FILAS ---
    // El bucle recorre todas las filas del juego (de arriba a abajo)
    for (int f = 0; f < p.filas; f++) {
        
        // Si el número de cápsulas que lleva el jugador en la fila 'f' 
        // es DIFERENTE (!=) al objetivo que exige el archivo de texto...
        if (p.margenFilaActual[f] != p.margenFilaRequerido[f]) {
            
            // ... se cancela el proceso de inmediato y la función avisa que aún no se cumple la regla.
            return false;
        }
    }

    // --- EVALUACIÓN DE LAS COLUMNAS ---
    // Si todas las filas estuvieron correctas, pasamos a revisar las columnas (de izquierda a derecha)
    for (int c = 0; c < p.columnas; c++) {
        
        // Si el conteo actual de la columna 'c' es DIFERENTE (!=) al requerido...
        if (p.margenColumnaActual[c] != p.margenColumnaRequerido[c]) {
            
            // ... frena la revisión de inmediato y devuelve "falso".
            return false;
        }
    }

    // --- ¡MÁRGENES PERFECTOS! ---
    // Si la computadora superó ambas listas de control sin activar ningún "return false", 
    // significa que todos los requerimientos numéricos se han cumplido con éxito.
    return true;
}

// Esta función evalúa si el jugador ha resuelto el rompecabezas por completo (devuelve true o false).
// Usa "const" porque solo examina el estado del juego, garantizando que no alterará el tablero.

// Evalúa si el rompecabezas está resuelto por completo (devuelve true o false).
// Usa "const" para garantizar que solo lee el tablero sin modificar su contenido.
bool puzzleGanado(const Puzzle& p) {
    
    // Si los contadores actuales NO coinciden con los requeridos, se cancela la victoria.
    if (!margenesCorrectos(p)) return false;
    
    // Recorre el tablero entero buscando cristales fila por fila...
    for (int f = 0; f < p.filas; f++) {
        // ...y columna por columna.
        for (int c = 0; c < p.columnas; c++) {
            
            // Si la celda es un CRISTAL ('X') y NO está correctamente activado (exactamente 1 vecino)...
            if (p.tablero[f][c] == CRISTAL && !cristalActivado(p, f, c)) {
                // ...el juego se detiene aquí y avisa que todavía no se ha ganado.
                return false;
            }
        }
    }
    
    // Si superó los márgenes y todos los cristales están encendidos, ¡el jugador ganó!
    return true;
}




/*
==================================================================================
   _____            _                  _      __     __               _          
  / ____|          | |                | |     \ \   / /              (_)         
 | |     ___  _ __ | |_ _ __ ___  _ __ | |      \ \_/ /   __ ___   ___ _ _____ ___ 
 | |    / _ \| '_ \| __| '__/ _ \| '_ \| |       \   /   / _` \ \ / / | / __/ __|
 | |___| (_) | | | | |_| | | (_) | | | | |        | |   | (_| |\ V /| | \__ \__ \
  \_____\___/|_| |_|\__|_|  \___/|_| |_|_|        |_|    \__,_| \_/ |_|_|___/___/
==================================================================================
*/





// Esta función intenta colocar una cápsula en las coordenadas indicadas (índices base 0).
// Devuelve una cadena de texto (aviso) si ocurre un error o se viola una regla de juego.
std::string ponerCapsula(Puzzle& p, int filaIndice, int columnaIndice) {
    // 1. Escudo de seguridad: si las coordenadas están fuera de los límites del tablero, avisa y detiene la acción.
    if (!posicionValida(p, filaIndice, columnaIndice)) return "fuera";
    
    // 2. Control de ocupación: si la casilla ya tiene un cristal ('X') o una cápsula ('#'), no se puede colocar nada encima.
    if (p.tablero[filaIndice][columnaIndice] != VACIO) return "ocupada";

    // --- ACCIÓN VÁLIDA ---
    // Coloca la cápsula en la celda del tablero.
    p.tablero[filaIndice][columnaIndice] = CAPSULA;
    // Suma un turno al contador del jugador.
    p.turnos = p.turnos + 1;
    // Actualiza inmediatamente las hojas de marcadores ("Actuales") de filas y columnas.
    recalcularMargenesActuales(p);

    // --- VALIDACIÓN DE REGLAS Y RESTRICCIONES ---
    
    // Regla de adyacencia: Las cápsulas no pueden tocarse entre sí (ni en diagonal).
    // Si el radar de 8 vecinos encuentra una o más cápsulas alrededor de la pieza que acabamos de poner...
    if (contarCapsulasVecinas8(p, filaIndice, columnaIndice) > 0) {
        // ... penaliza al jugador sumando una jugada inválida y regresa el aviso "separacion".
        p.invalidas = p.invalidas + 1;
        return "separacion";
    }
    
    // Exceso en filas: Si al poner esta cápsula el jugador superó el límite numérico requerido para esa fila...
    if (p.margenFilaActual[filaIndice] > p.margenFilaRequerido[filaIndice]) {
        // ... suma una jugada inválida y regresa el aviso "fila".
        p.invalidas = p.invalidas + 1;
        return "fila";
    }
    
    // Exceso en columnas: Si al poner esta cápsula se superó el límite numérico requerido para esa columna...
    if (p.margenColumnaActual[columnaIndice] > p.margenColumnaRequerido[columnaIndice]) {
        // ... suma una jugada inválida y regresa el aviso "columna".
        p.invalidas = p.invalidas + 1;
        return "columna";
    }
    
    // Si la cápsula se colocó con éxito y respetó todas las reglas del juego, devuelve un texto vacío.
    return "";
}

// Esta función se encarga de quitar una cápsula del tablero para corregir un movimiento.
std::string retirarCapsula(Puzzle& p, int filaIndice, int columnaIndice) {
    // Escudo de seguridad: si las coordenadas están fuera de la cuadrícula, detiene la acción.
    if (!posicionValida(p, filaIndice, columnaIndice)) return "fuera";
    
    // Control de vaciado: si el usuario intenta retirar una cápsula en un lugar donde no hay ninguna, avisa.
    if (p.tablero[filaIndice][columnaIndice] != CAPSULA) return "vacia";

    // --- ACCIÓN VÁLIDA ---
    // Limpia la celda del tablero volviendo a colocar el carácter de vacío ('.').
    p.tablero[filaIndice][columnaIndice] = VACIO;
    // Retirar una pieza también consume un turno en el contador del juego.
    p.turnos = p.turnos + 1;
    // Vuelve a contar las cápsulas del tablero para actualizar los marcadores.
    recalcularMargenesActuales(p);
    
    // Operación exitosa.
    return "";
}

// Función auxiliar encargada de contar de forma absoluta cuántas cápsulas hay en todo el mapa.
int contarCapsulasTotales(const Puzzle& p) {
    int contador = 0;
    // El bucle anidado (filas y columnas) recorre la matriz celda por celda.
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            // Si la celda evaluada es una cápsula, incrementa el conteo.
            if (p.tablero[f][c] == CAPSULA) contador++;
        }
    }
    // Devuelve el total bruto de cápsulas puestas en el tablero.
    return contador;
}

int contarCristales(const Puzzle& p) {
    int contador = 0;
    for (int f = 0; f < p.filas; f++) {
        for (int c = 0; c < p.columnas; c++) {
            if (p.tablero[f][c] == CRISTAL) {
                contador = contador + 1;
            }
        }
    }
    return contador;
}

// Calcula la puntuación del jugador basándose en su rendimiento táctico.
int calcularPuntaje(const Puzzle& p) {
    // Obtiene la cantidad de cápsulas que se encuentran actualmente en el tablero.
    int correctas = contarCapsulasTotales(p);
    
    // Fórmula matemática del puntaje:
    // + 150 puntos por cada cápsula colocada.
    // - 100 puntos por cada error cometido (jugadas inválidas).
    // - 2 puntos por cada turno consumido (para premiar la velocidad/eficiencia).
    int puntaje = correctas * 150 - p.invalidas * 100 - p.turnos * 2;
    
    // Control de puntaje negativo: si el jugador cometió demasiados errores y su puntuación baja de cero, 
    // el juego lo congela en 0 para evitar mostrar puntuaciones negativas raras.
    if (puntaje < 0) puntaje = 0;
    
    // Devuelve la puntuación final calculada.
    return puntaje;
}





// El cerebro y motor principal del programa. Controla el flujo del juego interactivo.
int main() {
    // Abre el canal de lectura hacia tu archivo de texto con los niveles en "datos/puzzles.txt".
    std::ifstream archivo("datos/puzzles.txt");
    if (!archivo) {
        std::cout << "no se pudo abrir el archivo\n";
        return 1;
    }

    // Declaramos en cero la variable que guardará la cantidad total de niveles que tiene el archivo.
    int cantidadPuzzles = 0;
    // Carga todos los puzzles desde el archivo y los guarda en una lista dinámica en memoria RAM.
    Puzzle* puzzles = leerTodosLosPuzzles(archivo, cantidadPuzzles);
    
    // Creamos un alias o atajo "p" para manejar directamente el primer nivel de la lista (índice 0).
    Puzzle& p = puzzles[0];

    // Variable para capturar la línea completa que escriba el usuario por el teclado.
    std::string linea;

    // --- INICIA EL BUCLE INFINITO DE JUEGO ---
    while (true) {
        // 1. Dibuja el tablero actual en pantalla con sus casillas y marcadores.
        dibujarPuzzle(p);
        
        // 2. Muestra el estado del juego en tiempo real (jugadas inválidas, turnos transcurridos y puntaje).
        std::cout << "estado=jugando|" << p.invalidas << "|" << p.turnos
                  << "|" << calcularPuntaje(p) << "\n";

        // 3. Verificación de victoria: si el jugador resolvió el puzzle, corta el bucle con "break".
        if (puzzleGanado(p)) {
            std::cout << "GANASTE\n";
            break;
        }

        // 4. Solicita una acción al jugador (ej: "C 1 2" para colocar una cápsula en la fila 1, columna 2).
        std::cout << "accion> ";
        // Si no se puede leer la entrada del usuario (por ejemplo, si se cierra la consola), rompe el bucle.
        if (!std::getline(std::cin, linea)) break;

        // Convierte la línea ingresada en un flujo para poder extraer el comando y las coordenadas individualmente.
        std::istringstream iss(linea);
        char comando;
        iss >> comando; // Extrae la letra del comando ('C', 'R', 'E' o 'P').

        // 5. Procesa comandos de juego que requieran coordenadas de fila y columna
        if (comando == 'C' || comando == 'R' || comando == 'E') {
            int fila, columna;
            iss >> fila >> columna; // Extrae los dos números de posición ingresados.
            
            std::string aviso;
            // Si el comando es 'C' (Colocar): resta 1 a las coordenadas para pasarlas a índices de C++ (0 a N-1).
            if (comando == 'C') {
                aviso = ponerCapsula(p, fila - 1, columna - 1);
            } 
            // Si el comando es 'R' (Retirar): hace lo mismo pero llama a la función de remover.
            else if (comando == 'R') {
                aviso = retirarCapsula(p, fila - 1, columna - 1);
            }

            // Si la función ejecutada devolvió algún mensaje de advertencia (ej: "Posición inválida"), lo muestra.
            if (!aviso.empty()) {
                std::cout << "aviso=" << aviso << "\n";
            }
        } 
        // 6. Procesa el comando de Pausa
        else if (comando == 'P') {
            std::cout << "pausado\n";
        }
    }

    // --- BLOQUE DE LIMPIEZA OBLIGATORIO DE MEMORIA RAM ---
    // Pasa por cada puzzle liberando sus arreglos y estructuras internas creadas con "new".
    for (int i = 0; i < cantidadPuzzles; i++) destruirPuzzle(puzzles[i]);
    // Elimina el arreglo que contenía la lista de puzzles.
    delete[] puzzles;
    // Cierra el archivo de texto de forma segura.
    archivo.close();
    
    return 0;
}
