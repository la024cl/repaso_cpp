# Archivos de texto y binarios
## Streams
En C++, un flujo se refiere a una secuencia de caracteres que se transfieren entre el programa y los dispositivos de entrada/salida (E/S). Las clases de flujo en C++ facilitan las operaciones de entrada y salida en archivos y otros dispositivos de E/S. Estas clases cuentan con características específicas para gestionar la entrada y salida del programa, lo que facilita la escritura de código portable que puede utilizarse en múltiples plataformas.

![alt text](image.png)

- Un ifstreamobjeto representa un flujo de archivo de entrada, que se utiliza para leer datos de un archivo. Dado que un ifstreames un tipo de istream, cualquier operación que se pueda realizar en un istreamtambién se puede realizar en un ifstream.
- Un ofstreames un flujo de archivo de salida y funciona exactamente como ifstreams, excepto que para salida en lugar de entrada.

## Bnaderas 
![alt text](image-2.png)

![alt text](image-1.png)

## Binarios
¿Por qué utilizar archivos binarios?
Los archivos binarios ofrecen varias ventajas sobre los archivos de texto:


✔ Lectura y escritura más rápidas.


✔ No se requiere conversión entre tipos de datos y texto.


✔ Adecuados para almacenar datos complejos como imágenes, vídeos y registros de bases de datos.

Manejo de archivos en C++
C++ proporciona la <fstream>biblioteca para el manejo de archivos. Contiene tres clases importantes:

ifstream→ Para leer archivos.

ofstream→ Para escribir archivos.

fstream→ Tanto para leer como para escribir.

Para trabajar con archivos binarios, utilizamos ios::binaryel modo al abrir un archivo.

Utilizamos esta .write()función para almacenar datos en un archivo binario.

Lectura de datos desde un archivo binario
Utilizamos esta .read()función para recuperar los datos almacenados.

![alt text](image-3.png)

![alt text](image-4.png)

![alt text](image-5.png)

size of
La cantidad exacta de bytes que se van a copiar desde esa dirección

 puntero
 Un puntero es una variable que guarda la dirección de otra variable.

 char*
Es la dirección donde empieza una tira de bytes

## apuntadores

Un puntero es una variable que almacena la dirección de memoria de un objeto. Los punteros se usan ampliamente en C y C++ para tres propósitos principales:

para asignar nuevos objetos en el montón,
para pasar funciones a otras funciones
para iterar sobre elementos en matrices u otras estructuras de datos.

- & El ampersand: es un operador de C++ y es comúnmente utilizado para los punteros. Este operador nos permite obtener la dirección de memoria de una variable cualquiera y es justo esto (la dirección en memoria) lo que utilizan los punteros para referenciar valores.

- * El asterisco es, por decirlo de alguna forma, el operador por excelencia de los punteros. SU utilidad radica en que si el valor de dicho apuntador corresponde a una dirección de memoria, el asterisco nos permite resolverla y acceder al valor almacenado allí.

- *
- Un apuntador es únicamente una dirección de memoria (un número) y el asterisco es el que hace la magia de obtener el valor referenciado por dicha dirección.
-  -> se usa como equivalente simplificiado de (*puntero). miembro 
- int ** guarda informacion de otro apuntador  
## explicar

- Comportamiento de strtok: Divide una cadena reemplazando los delimitadores directamente por caracteres '\0', por lo que altera permanentemente la cadena de entrada y no debe usarse sobre literales de solo lectura.
- Comparar cadenas con ==: Compara las direcciones de memoria de los punteros en lugar de comparar el texto (debe usarse strcmp)
- Olvidar el terminador '\0': Causa que las funciones sigan leyendo memoria arbitraria adyacente
- Desbordamiento de buffer (buffer overflow): Intentar escribir más caracteres de los que caben en el buffer destino
- Truncamiento no terminado en strncpy: Si la cadena de origen es igual o más larga que el límite $n$, strncpy no coloca el terminador nulo al final.
- Modificar un literal de texto: Los literales (ej. "Hola") se almacenan en zonas de memoria de solo lectura; modificarlos provoca un fallo de segmentación (Bus error).
- Uso incorrecto de strtok: Ejecutarlo sobre literales rompe el programa, y aplicarlo sobre variables modifica la cadena original sin crear copias.
- strlen dentro de la condición de un bucle for: Reevalúa y recorre la cadena completa en cada iteración, volviendo el bucle sumamente ineficiente.  


