# Archivos de texto y binarios
## Streams
En C++, un flujo se refiere a una secuencia de caracteres que se transfieren entre el programa y los dispositivos de entrada/salida (E/S). Las clases de flujo en C++ facilitan las operaciones de entrada y salida en archivos y otros dispositivos de E/S. Estas clases cuentan con características específicas para gestionar la entrada y salida del programa, lo que facilita la escritura de código portable que puede utilizarse en múltiples plataformas.

![alt text](image.png)

- Un ifstreamobjeto representa un flujo de archivo de entrada, que se utiliza para leer datos de un archivo. Dado que un ifstreames un tipo de istream, cualquier operación que se pueda realizar en un istreamtambién se puede realizar en un ifstream.
- Un ofstreames un flujo de archivo de salida y funciona exactamente como ifstreams, excepto que para salida en lugar de entrada.

## Bnaderas 
![alt text](image-2.png)

![alt text](image-1.png)

## los modos de apertura de los archivos
¿Por qué utilizar archivos binarios?
Los archivos binarios ofrecen varias ventajas sobre los archivos de texto:
✔ Lectura y escritura más rápidas.
✔ No se requiere conversión entre tipos de datos y texto.
✔ Adecuados para almacenar datos complejos como imágenes, vídeos y registros de bases de datos.

2. Manejo de archivos en C++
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
## los modos de posición