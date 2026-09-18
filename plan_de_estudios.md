#  Día 1, 2 y 3: Repaso de Fundamentos de C++ y Estructuración Básica
## Temas para desarrollar:
- Entorno y compilación: Anatomía de un programa C++, namespaces (std::) y compilación limpia mediante la terminal con g++ -std=c++17 -Wall1more_horiz.
- Tipos de datos y límites: Tipos base (bool, char, int, float, double), modificadores (signed, unsigned, short, long), inspección de memoria con sizeof y prevención de overflow (desbordamiento)2more_horiz.
- Conversión de tipos: Casting explícito con static_cast, conversiones de texto a número (std::stoi, std::stod), to_string y manejo de excepciones (try/catch)2more_horiz.
- Control de flujo: Condicionales (if/else, ternario, switch), ciclos (while, for, do-while, range-based for) y palabras clave (break, continue)2more_horiz.
- Arreglos, funciones y estructuras: Declaración de arreglos y matrices, paso de parámetros a funciones y creación de tipos complejos con struct2more_horiz.
- Algoritmos elementales: Algoritmos de ordenamiento de Burbuja e Inserción e intuición de complejidad $O(n^2)$2more_horiz.

____________________________________________________________________________________________
#  Día 4 y 5: Persistencia de Datos y Manejo de Archivos (Texto y Binario)
## Temas para desarrollar:
- Almacenamiento y rutas: RAM vs. Disco/SSD y manejo de rutas absolutas vs. relativas desde la carpeta de trabajo27more_horiz.
- Flujos I/O (<fstream>): Clases ifstream, ofstream, fstream, el ciclo de 4 pasos (abrir, verificar con is_open(), operar y cerrar) y las banderas de estado (good, eof, fail, bad)30more_horiz.
- Archivos de texto: Lectura segura de renglones con while(getline(...)) (evitando la trampa de while(!eof())), formateo de precisión (setprecision, max_digits10) y parseo de registros CSV con stringstream30more_horiz.
- Modos de apertura y búfer: Diferencia entre ios::out, ios::app, ios::ate y ios::trunc, así como el uso de flush() frente a endl30more_horiz.
- Archivos binarios: Métodos write() y read(), reinterpretación de memoria con reinterpret_cast<char*>, empaquetado/alineación (padding) en estructuras y validación con static_assert(std::is_trivially_copyable)30more_horiz.
- Acceso aleatorio y cabeceras: Posicionamiento con seekg, seekp, tellg, tellp y validación de archivos binarios mediante encabezados personalizados (struct Encabezado) y números mágicos30more_horiz.
- Dinámica recomendada: Crear un lector que identifique firmas de archivos reales (PNG, PDF, ZIP) leyendo sus primeros bytes (magic numbers)50more_horiz.

____________________________________________________________________________________________
# Día 6: Modelo de Memoria en C++ y Fundamentos de Apuntadores
## Temas para desarrollar:
- Organización de la RAM: Zonas de memoria (Globales/Estáticas, Pila/Stack y Montón/Heap) y comportamiento del marco de la pila53more_horiz.
- El Apuntador: Obtención de direcciones con el operador &, declaración (T*), operador de desreferencia (*) y asignación por dirección53more_horiz.
- Los 3 estados del puntero: Válido, Nulo (nullptr y la importancia de las guardas de seguridad) y Colgante (dangling pointer al retornar la dirección de variables locales)53more_horiz.
- Paso de parámetros a funciones: Comparativa entre paso Por Valor (copia), Por Apuntador (dirección + guarda) y Por Referencia (&)53more_horiz.
- Aritmética y arreglos: Escalado automático de p + 1 según el sizeof(T), decaimiento de arreglos a punteros (array decay) y pérdida de la información del tamaño al pasar por parámetro53more_horiz.

____________________________________________________________________________________________
# Día 7: Memoria Dinámica (Heap), Matrices Dinámicas y Manejo de Propiedad
## Temas para desarrollar:
- Operadores new y delete: Solicitud de bloques individuales y arreglos dinámicos en el Heap con new[] y delete[]72more_horiz.
- Matrices dinámicas: Construcción de matrices dinámicas mediante arreglos de punteros (int**, filas sueltas) frente a la alternativa de bloque único continuo (int* indexado con f * columnas + c)72more_horiz.
- Propiedad (Ownership) y Patrones: Quién debe liberar la memoria (Dueño local, Fábrica, Préstamo y struct dueño)72more_horiz.
- Los 8 errores fatales del Heap: Fugas de memoria (memory leaks), doble delete, uso tras liberación (use-after-free), desbordamientos y liberación en orden inverso72more_horiz.
- Herramientas de depuración e indirección: Uso de AddressSanitizer, leaks y valgrind, además de modificadores const en punteros e indirecciones múltiples (int**, int***)72more_horiz.

____________________________________________________________________________________________
# Día 8 y 9: Cadenas Estilo C (C-Strings) y la Librería <cstring>
## Temas para desarrollar:
- La cadena estilo C: Arreglo de char que finaliza en el carácter nulo ('\0') y la regla de reserva (longitud + 1)94more_horiz.
- Medición e impacto de UTF-8: Diferencia entre sizeof (capacidad reservada) y strlen (conteo de bytes hasta el '\0'), y por qué caracteres especiales (como la ñ o tildes) consumen múltiples bytes94more_horiz.
- Manipulación con <cstring>: Uso de strlen, strcpy/strncpy, strcat, strcmp (comparación por bytes vs. el error de comparar direcciones con ==), strstr, strchr y strtok (particionado in-place y sus riesgos)94more_horiz.
- Los 7 errores clásicos con C-strings: Olvidar el '\0', desbordamiento de búfer en destino, modificación de literales en memoria de solo lectura (Bus error) y la trampa de colocar strlen dentro de la condición de un ciclo ($O(n^2)$)94more_horiz.
- Seguridad: Análisis de vulnerabilidades históricas (desbordamiento de búfer con gets() en el gusano Morris de 1988) y alternativas seguras (strlcpy, snprintf)94more_horiz.


