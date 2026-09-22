# Archivos de texto y binarios
## Streams
En C++, un flujo se refiere a una secuencia de caracteres que se transfieren entre el programa y los dispositivos de entrada/salida (E/S). Las clases de flujo en C++ facilitan las operaciones de entrada y salida en archivos y otros dispositivos de E/S. Estas clases cuentan con características específicas para gestionar la entrada y salida del programa, lo que facilita la escritura de código portable que puede utilizarse en múltiples plataformas.

![alt text](image.png)

- Un ifstreamobjeto representa un flujo de archivo de entrada, que se utiliza para leer datos de un archivo. Dado que un ifstreames un tipo de istream, cualquier operación que se pueda realizar en un istreamtambién se puede realizar en un ifstream.
- Un ofstreames un flujo de archivo de salida y funciona exactamente como ifstreams, excepto que para salida en lugar de entrada.

## Banderas 
![alt text](image-2.png)

![alt text](image-1.png)

## los modos de apertura de los archivos
Modos de apertura al abrir un archivo, puedes añadir un segundo parámetro opcional (modo) para controlar cómo se comporta el flujo


 - ios::in: Abre el archivo para lectura (por defecto en ifstream)

- ios::out: Abre el archivo para escritura (por defecto en ofstream)
 
- ios::app: Añade datos al final del archivo sin borrar el contenido previo

-  ios::binary: Trata el archivo como binario en lugar de texto

- ios::trunc: Borra todo el contenido anterior del archivo si ya existe.


![alt text](image-3.png)



## Binarios
1. ¿Por qué utilizar archivos binarios?

Los archivos binarios ofrecen varias ventajas sobre los archivos de texto:

✔ Lectura y escritura más rápidas.


✔ No se requiere conversión entre tipos de datos y texto.


✔ Adecuados para almacenar datos complejos como imágenes, vídeos y registros de bases de datos.

Para trabajar con archivos binarios, utilizamos ios::binary el modo al abrir un archivo.
Utilizamos esta .write()función para almacenar datos en un archivo binario.

Lectura de datos desde un archivo binario
Utilizamos esta .read()función para recuperar los datos almacenados.

![alt text](image-5.png)

- Los cuatro metodos de posición

![alt text](image-6.png)

- puntero es una variable que guarda la dirección de otra variable

![alt text](image-4.png)

- char* es la dirección donde empieza una tira de bytes

- sizeof es la cantidad exacta de bytes que se van a copiar desde esa dirección


## Apuntadores

## los modos de posición