// AI Usage for: leaderboard binario (cabecera, marcas, bloques, carga, orden y guardado)
// Herramienta: Claude
// Prompt: "Ayudame a corregir mi codigo porque no me esta funcionando"
// Qué corregí: <completa tú: qué cambiaste o comprobaste y cómo lo supiste, por ejemplo con od o un caso de casos/>

// ============================================================
// INCLUDES: las herramientas que usa este archivo
// ============================================================

// <fstream>: std::ifstream (leer archivos) y std::ofstream (escribir archivos)
#include <fstream>
// <iostream>: std::cout para imprimir en pantalla
#include <iostream>
// <string>: std::string, el tipo de texto de C++
#include <string>

// <cstddef>: define size_t, un entero sin signo que sirve para tamaños y posiciones
#include <cstddef>
// <cstdint>: define uint8_t (un byte, 0 a 255) y uint32_t (entero de 4 bytes sin signo)
#include <cstdint>
// <ctime>: funciones de fecha y hora (time, localtime, strftime)
#include <ctime>

// Includes propios del proyecto (con comillas)
// bytes.h: ponEntero y leeEntero (pasan un entero a bytes y de bytes a entero)
#include "bytes.h"
// Leaderboard.h: los structs Marca, BloqueLeaderboard, Leaderboard y las constantes CECC_...
#include "Leaderboard.h"

// Módulo Leaderboard — pareja Canabal/Rodriguez

// ============================================================
// Auxiliares de texto de ancho fijo
// ============================================================
// En el archivo binario, un nombre SIEMPRE ocupa 20 bytes (ancho fijo).
// Si el nombre es más corto, lo que sobra se rellena con ceros.
// Estas dos funciones pasan de std::string a bytes y de bytes a std::string.

// copia el texto al buffer; lo que sobra del ancho queda como estaba (el buffer viene en ceros)
// "static" = esta función solo se puede usar dentro de este archivo.
// destino: dónde empezar a escribir. texto: lo que se copia. ancho: cuántos bytes como máximo.
static void escribirTexto(uint8_t* destino, const std::string& texto, size_t ancho) {
    // Copiamos letra por letra. Nos detenemos cuando:
    //  - ya llenamos el ancho (así un texto largo se CORTA), o
    //  - ya no quedan letras en el texto (i < texto.size()).
    for (size_t i = 0; i < ancho && i < texto.size(); i++) {
        // static_cast<uint8_t> convierte el char a un byte (número 0 a 255)
        destino[i] = static_cast<uint8_t>(texto[i]);
    }
    // No rellenamos con ceros aquí: el buffer ya viene lleno de ceros desde guardarLeaderboard.
}

// lee hasta 'ancho' bytes, deteniéndose en el primer cero de relleno
static std::string leerTexto(const uint8_t* origen, size_t ancho) {
    // Empezamos con un texto vacío y le vamos agregando letras
    std::string texto;
    // Recorre hasta 'ancho' bytes, pero se detiene si encuentra un 0 (el relleno)
    for (size_t i = 0; i < ancho && origen[i] != 0; i++) {
        // Convierte el byte a char y lo pega al final del texto
        texto += static_cast<char>(origen[i]);
    }
    return texto;
}

// ============================================================
// Memoria
// ============================================================

// Crea un leaderboard vacío: sin bloques y sin memoria pedida todavía
Leaderboard crearLeaderboardVacio() {
    Leaderboard t;
    t.cantidad = 0;        // 0 bloques (0 puzzles con marcas)
    t.bloques = nullptr;   // nullptr = no apunta a ninguna memoria
    return t;
}

// Devuelve TODA la memoria que pidió el leaderboard
void destruirLeaderboard(Leaderboard& t) {
    // Primero cada bloque: cada uno pidió su propio arreglo de marcas con new[]
    for (int i = 0; i < t.cantidad; i++) {
        delete[] t.bloques[i].marcas;
    }
    // Después el arreglo de bloques (que también se pidió con new[])
    delete[] t.bloques;
    // Dejamos el leaderboard en estado "vacío" para que no quede apuntando a memoria ya devuelta
    t.bloques = nullptr;
    t.cantidad = 0;
}

// ============================================================
// Orden (a mano, sin std::sort)
// ============================================================

// inserción estable: de mayor a menor; con puntajes iguales se queda primero el que ya estaba
// Idea: la parte de la izquierda siempre está ordenada. Tomamos la siguiente marca
// ("clave") y la vamos metiendo en el lugar que le toca dentro de esa parte ordenada.
static void ordenarMarcas(Marca* marcas, int n) {
    // Empieza en 1 porque una sola marca (la posición 0) ya está "ordenada"
    for (int i = 1; i < n; i++) {
        // Guardamos la marca que vamos a colocar (una copia, para no perderla al mover otras)
        Marca clave = marcas[i];
        // j apunta a la marca justo a la izquierda de la clave
        int j = i - 1;
        // Mientras haya marcas a la izquierda con MENOS puntaje que la clave...
        // (usamos < estricto: con puntajes iguales NO se mueve, por eso es "estable")
        while (j >= 0 && marcas[j].puntaje < clave.puntaje) {
            // ...las corremos un lugar a la derecha para abrir espacio
            marcas[j + 1] = marcas[j];
            j--;
        }
        // Ya encontramos el hueco: aquí va la clave
        marcas[j + 1] = clave;
    }
}

// ============================================================
// Cargar (§6.1 a §6.4)
// ============================================================

// Lee leaderboard.bin. Devuelve un texto que explica qué pasó:
// "correcta", "archivo nuevo", "firma incorrecta", "version N desconocida" o "truncado"
std::string cargarLeaderboard(Leaderboard& t, const std::string& ruta) {
    // Abrimos el archivo en modo binario (std::ios::binary): se leen bytes tal cual, sin traducir nada
    std::ifstream archivo(ruta, std::ios::binary);
    // Si no se pudo abrir, el archivo no existe todavía: es la primera vez que se corre
    if (!archivo) return "archivo nuevo";

    // --- Averiguar cuántos bytes mide el archivo ---
    // Nos vamos al final del archivo...
    archivo.seekg(0, std::ios::end);
    // ...y preguntamos en qué posición estamos: eso es el tamaño total en bytes
    std::streamoff medida = archivo.tellg();
    // Volvemos al principio para poder leerlo desde el inicio
    archivo.seekg(0, std::ios::beg);

    // Si no alcanza ni para la cabecera (8 bytes), el archivo está truncado (cortado)
    if (medida < 0 || static_cast<size_t>(medida) < CECC_TAM_CABECERA) return "truncado";
    // Guardamos el tamaño como size_t (número sin signo, ideal para tamaños)
    size_t tamano = static_cast<size_t>(medida);

    // el archivo entero pasa a un arreglo de bytes pedido con new[]
    // "datos" tendrá TODOS los bytes del archivo, uno por posición
    uint8_t* datos = new uint8_t[tamano];
    // Leemos todo el archivo de una vez hacia el arreglo
    // (reinterpret_cast hace que C++ trate los bytes como char, que es lo que espera read)
    archivo.read(reinterpret_cast<char*>(datos), medida);

    // --- Revisar la cabecera (los primeros 8 bytes) ---
    // cabecera: firma, versión, banderas, cuántos puzzles, tamMarca
    // Bytes 0 a 3: la firma, que debe ser las letras C E L B
    if (datos[0] != 'C' || datos[1] != 'E' || datos[2] != 'L' || datos[3] != 'B') {
        delete[] datos;             // antes de salir devolvemos la memoria pedida
        return "firma incorrecta";
    }
    // Byte 4: la versión. Solo entendemos la versión 1 (CECC_VERSION)
    if (datos[4] != CECC_VERSION) {
        // Armamos el mensaje "version N desconocida" con el número que traía el archivo
        std::string diagnostico = "version " + std::to_string(static_cast<int>(datos[4])) + " desconocida";
        delete[] datos;             // devolvemos la memoria antes de salir
        return diagnostico;
    }
    // datos[5] son las banderas: una bandera desconocida con versión correcta se ignora
    // (por eso no hacemos nada con el byte 5)

    // Byte 6: cuántos puzzles (bloques) trae el archivo
    int cantidadPuzzles = datos[6];
    // Byte 7: cuánto mide cada marca según el archivo (debería ser 43)
    size_t tamMarca = datos[7];
    // Los campos de una marca miden 43 como mínimo: si dice menos, usamos 43
    if (tamMarca < CECC_TAM_MARCA) tamMarca = CECC_TAM_MARCA;

    // Pedimos memoria para tantos bloques como puzzles dice la cabecera
    t.bloques = new BloqueLeaderboard[cantidadPuzzles];
    // Empezamos contando 0: iremos sumando a medida que cada bloque tenga memoria pedida
    t.cantidad = 0;

    // pos es "por dónde vamos leyendo" dentro del arreglo de bytes. Empezamos después de la cabecera.
    size_t pos = CECC_TAM_CABECERA;

    // --- Leer cada bloque (un bloque = un puzzle con sus marcas) ---
    for (int i = 0; i < cantidadPuzzles; i++) {
        // Si no queda espacio ni para la cabecera del bloque (21 bytes), dejamos de leer
        if (pos + CECC_TAM_BLOQUE_CABECERA > tamano) break;

        // b es otro nombre para el bloque número i (referencia, no copia)
        BloqueLeaderboard& b = t.bloques[i];
        // Los primeros 20 bytes del bloque: el nombre del puzzle
        b.puzzle = leerTexto(datos + pos, CECC_LARGO_NOMBRE);
        // El byte siguiente (posición 20 del bloque): cuántas marcas trae este puzzle
        int n = datos[pos + CECC_LARGO_NOMBRE];
        // Avanzamos pos: ya leímos la cabecera del bloque (20 + 1 = 21 bytes)
        pos += CECC_TAM_BLOQUE_CABECERA;

        // Capacidad = espacio que pedimos. Mínimo 10 (el máximo permitido);
        // si el archivo dice más de 10, pedimos lo que dice para no desbordarnos al leer.
        b.capacidad = (n > CECC_MAX_MARCAS) ? n : CECC_MAX_MARCAS;
        // Pedimos memoria para las marcas de este bloque
        b.marcas = new Marca[b.capacidad];
        // Todavía no hemos guardado ninguna marca
        b.cantidad = 0;
        // ya hay memoria pedida en este bloque: destruirLeaderboard debe liberarla
        // (por eso lo contamos YA, aunque después el bloque se lea incompleto)
        t.cantidad++;

        // --- Leer las n marcas del bloque ---
        for (int j = 0; j < n; j++) {
            // Si no queda espacio para una marca completa, dejamos de leer este bloque
            if (pos + tamMarca > tamano) break;

            // m es la marca donde vamos a guardar lo que leemos (referencia)
            Marca& m = b.marcas[b.cantidad];
            // Bytes 0 a 19 de la marca: nombre del jugador
            m.jugador = leerTexto(datos + pos, CECC_LARGO_NOMBRE);
            // Bytes 20 a 23: el puntaje, 4 bytes con el byte bajo primero.
            // leeEntero los junta en un número.
            m.puntaje = static_cast<int>(leeEntero(datos, pos + CECC_LARGO_NOMBRE, 4));
            // Bytes 24 a 42: la fecha como texto de 19 caracteres
            m.fecha = leerTexto(datos + pos + CECC_LARGO_NOMBRE + 4, CECC_LARGO_FECHA);
            // Ya guardamos una marca más
            b.cantidad++;
            // Saltamos a la siguiente marca usando el tamaño que dijo la cabecera
            pos += tamMarca;
        }

        // El archivo puede venir desordenado: ordenamos las marcas de mayor a menor
        ordenarMarcas(b.marcas, b.cantidad);
        // Si el archivo traía más de 10 marcas, nos quedamos solo con las 10 mejores
        if (b.cantidad > CECC_MAX_MARCAS) b.cantidad = CECC_MAX_MARCAS;
    }

    // Ya copiamos todo a nuestras estructuras: el arreglo de bytes no se necesita más
    delete[] datos;
    return "correcta";
}

// ============================================================
// Guardar (§6.1 a §6.6)
// ============================================================

// Escribe TODO el leaderboard en el archivo (lo reescribe completo).
// Devuelve true si salió bien y false si no se pudo escribir.
bool guardarLeaderboard(const Leaderboard& t, const std::string& ruta) {
    // --- Paso 1: calcular cuántos bytes va a medir el archivo ---
    // un puzzle sin marcas no lleva bloque
    int bloquesConMarcas = 0;
    // Empezamos contando la cabecera del archivo (8 bytes)
    size_t total = CECC_TAM_CABECERA;
    for (int i = 0; i < t.cantidad; i++) {
        if (t.bloques[i].cantidad > 0) {
            bloquesConMarcas++;
            // Cada bloque suma su cabecera (21 bytes) + 43 bytes por cada marca
            total += CECC_TAM_BLOQUE_CABECERA + CECC_TAM_MARCA * static_cast<size_t>(t.bloques[i].cantidad);
        }
    }

    // --- Paso 2: pedir el arreglo de bytes y llenarlo de ceros ---
    uint8_t* buffer = new uint8_t[total];
    // Ponemos todo en cero: así el relleno de los nombres cortos queda listo
    for (size_t i = 0; i < total; i++) buffer[i] = 0;

    // --- Paso 3: escribir la cabecera de 8 bytes (campo por campo) ---
    // cabecera de 8 bytes
    buffer[0] = 'C';   // firma: C
    buffer[1] = 'E';   // firma: E
    buffer[2] = 'L';   // firma: L
    buffer[3] = 'B';   // firma: B
    buffer[4] = static_cast<uint8_t>(CECC_VERSION);          // versión = 1
    buffer[5] = 0;  // banderas: ninguna definida en la versión 1
    buffer[6] = static_cast<uint8_t>(bloquesConMarcas);      // cuántos puzzles trae
    buffer[7] = static_cast<uint8_t>(CECC_TAM_MARCA);        // tamaño de cada marca = 43

    // --- Paso 4: escribir cada bloque y sus marcas ---
    // pos es "por dónde vamos escribiendo". Empezamos justo después de la cabecera.
    size_t pos = CECC_TAM_CABECERA;
    for (int i = 0; i < t.cantidad; i++) {
        // const: aquí solo LEEMOS el bloque, no lo modificamos
        const BloqueLeaderboard& b = t.bloques[i];
        // Un puzzle sin marcas no se escribe: pasamos al siguiente
        if (b.cantidad == 0) continue;

        // Nombre del puzzle (20 bytes de ancho fijo)
        escribirTexto(buffer + pos, b.puzzle, CECC_LARGO_NOMBRE);
        // Byte 20 del bloque: cuántas marcas trae
        buffer[pos + CECC_LARGO_NOMBRE] = static_cast<uint8_t>(b.cantidad);
        // Avanzamos 21 bytes (nombre + cantidad)
        pos += CECC_TAM_BLOQUE_CABECERA;

        // Ahora cada marca del bloque, en orden (ya están de mayor a menor)
        for (int j = 0; j < b.cantidad; j++) {
            const Marca& m = b.marcas[j];
            // Bytes 0 a 19: nombre del jugador
            escribirTexto(buffer + pos, m.jugador, CECC_LARGO_NOMBRE);
            // Bytes 20 a 23: el puntaje.
            // ponEntero avanza el índice que le pasamos (va por referencia), así que le damos
            // una copia (posPuntaje) para que NO mueva nuestro "pos" principal.
            size_t posPuntaje = pos + CECC_LARGO_NOMBRE;
            // Escribe el puntaje en 4 bytes, byte bajo primero (888 queda como 78 03 00 00)
            ponEntero(buffer, posPuntaje, static_cast<uint32_t>(m.puntaje), 4);
            // Bytes 24 a 42: la fecha como texto de 19 caracteres
            escribirTexto(buffer + pos + CECC_LARGO_NOMBRE + 4, m.fecha, CECC_LARGO_FECHA);
            // Pasamos a la siguiente marca (43 bytes más adelante)
            pos += CECC_TAM_MARCA;
        }
    }

    // --- Paso 5: escribir el arreglo completo en el archivo ---
    // std::ios::binary = bytes tal cual; std::ios::trunc = borra lo que hubiera antes
    // (reescribimos el archivo entero, incluyendo los puzzles que esta partida no tocó)
    std::ofstream salida(ruta, std::ios::binary | std::ios::trunc);
    if (!salida) {
        // No se pudo abrir para escribir: devolvemos la memoria y avisamos con false
        delete[] buffer;
        return false;
    }
    // Escribe los 'total' bytes del buffer
    salida.write(reinterpret_cast<const char*>(buffer), static_cast<std::streamsize>(total));
    // good() dice si todo salió bien al escribir
    bool bien = salida.good();
    // Ya no necesitamos el buffer: devolvemos la memoria
    delete[] buffer;
    return bien;
}

// ============================================================
// Agregar una marca
// ============================================================

// Inserta una marca nueva en el bloque de su puzzle, dejándola en el lugar que le toca
void agregarMarca(Leaderboard& t, const std::string& puzzle, const std::string& jugador,
                  int puntaje, const std::string& fecha) {
    // --- Paso 1: buscar si ese puzzle ya tiene bloque ---
    // -1 significa "todavía no lo encontré"
    int indice = -1;
    for (int i = 0; i < t.cantidad; i++) {
        if (t.bloques[i].puzzle == puzzle) {
            indice = i;   // lo encontramos: guardamos su posición
            break;        // ya no hace falta seguir buscando
        }
    }

    // --- Paso 2: si no existe, crear el bloque nuevo al final ---
    // puzzle que estrena marca: se agrega un bloque de último (arreglo de un espacio más)
    if (indice == -1) {
        // Un arreglo no se puede "estirar": pedimos uno con un espacio más...
        BloqueLeaderboard* nuevos = new BloqueLeaderboard[t.cantidad + 1];
        // ...y copiamos los bloques que ya teníamos
        for (int i = 0; i < t.cantidad; i++) {
            nuevos[i] = t.bloques[i];  // copia los punteros a marcas: no se duplica esa memoria
        }
        // Devolvemos el arreglo viejo (solo el arreglo de bloques; las marcas siguen vivas
        // porque los bloques nuevos apuntan a ellas)
        delete[] t.bloques;
        // Ahora el leaderboard usa el arreglo nuevo
        t.bloques = nuevos;

        // El nuevo bloque queda en la última posición
        indice = t.cantidad;
        t.cantidad++;
        // Lo dejamos listo: nombre, capacidad de 10 marcas, ninguna marca guardada aún
        t.bloques[indice].puzzle = puzzle;
        t.bloques[indice].capacidad = CECC_MAX_MARCAS;
        t.bloques[indice].cantidad = 0;
        t.bloques[indice].marcas = new Marca[CECC_MAX_MARCAS];
    }

    // b es el bloque de este puzzle (referencia, no copia)
    BloqueLeaderboard& b = t.bloques[indice];

    // --- Paso 3: decidir en qué posición empieza la marca nueva ---
    int posicion;
    if (b.cantidad < CECC_MAX_MARCAS) {
        // Hay espacio: la marca entra al final y el bloque tiene una marca más
        posicion = b.cantidad;
        b.cantidad++;
    } else {
        // lleno: entra solo si supera a la última (un empate se queda debajo), y la última sale
        // Si el puntaje no supera al de la última, no entra: salimos sin hacer nada
        if (puntaje <= b.marcas[b.cantidad - 1].puntaje) return;
        // Si entra, ocupará el lugar de la última (que sale del top 10)
        posicion = b.cantidad - 1;
    }

    // --- Paso 4: subirla hasta su lugar ---
    // sube mientras la de arriba tenga MENOS puntaje: con empate no sube
    while (posicion > 0 && b.marcas[posicion - 1].puntaje < puntaje) {
        // La de arriba baja un lugar
        b.marcas[posicion] = b.marcas[posicion - 1];
        posicion--;
    }
    // Ya está el hueco correcto: guardamos la marca nueva
    b.marcas[posicion].jugador = jugador;
    b.marcas[posicion].puntaje = puntaje;
    b.marcas[posicion].fecha = fecha;
}

// ============================================================
// Mostrar y fecha
// ============================================================

// criterio de la rubrica: 🏆 muestra el leaderboard agrupado por puzzle y ordenado
void mostrarLeaderboard(const Leaderboard& t) {
    std::cout << "--- LEADERBOARD GALACTICO ---\n";
    // Bandera para saber si imprimimos al menos una marca
    bool hayMarcas = false;
    // Recorremos cada bloque (cada puzzle)...
    for (int i = 0; i < t.cantidad; i++) {
        const BloqueLeaderboard& b = t.bloques[i];
        // ...y dentro de cada uno, sus marcas en orden (de mayor a menor puntaje)
        for (int j = 0; j < b.cantidad; j++) {
            // Línea que lee el calificador: marca=puzzle|jugador|puntaje|fecha
            std::cout << "marca=" << b.puzzle << "|" << b.marcas[j].jugador << "|"
                      << b.marcas[j].puntaje << "|" << b.marcas[j].fecha << "\n";
            hayMarcas = true;
        }
    }
    // Si no se imprimió ninguna marca, lo decimos
    if (!hayMarcas) std::cout << "(todavia no hay marcas)\n";
}

// Devuelve la fecha y hora actuales como texto: "YYYY-MM-DD HH:MM:SS" (19 caracteres)
std::string fechaActual() {
    // time(nullptr) = segundos que han pasado desde el 1 de enero de 1970
    std::time_t ahora = std::time(nullptr);
    // localtime convierte esos segundos a año, mes, día, hora... en la zona horaria local
    std::tm* local = std::localtime(&ahora);
    // Espacio donde se escribirá el texto (32 alcanza de sobra para 19 caracteres + el final)
    char buffer[32];
    // strftime da formato: %Y año, %m mes, %d día, %H hora, %M minuto, %S segundo
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    // Convertimos ese texto de C a std::string y lo devolvemos
    return std::string(buffer);
}