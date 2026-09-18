# Arreglos 
Los vectores o arrays o arreglos de una dimensión (como los quieras llamar), son utilizados para almacenar múltiples valores en una única variable. En un aspecto más profundo, este tipo de arrays (vectores), permiten almacenar muchos valores en posiciones de memoria continuas, lo cual permite acceder a un valor u otro de manera rápida y sencilla. 

## Cómo declarar un Array de una dimensión o Vector en C++?
Para declarar un vector en C++, se deben seguir las mismas normas básicas que se siguen para declarar una variable cualquiera, con un pequeño cambio en la sintaxis. Para declarar un vector, arreglo o como lo quieras llamar, necesitaremos saber el tipo de los datos que irán al interior de este, es decir, serán número enteros, o numero decimales o cadenas de texto, etc. 

![14](image-13.png)

# Matrices
Las  matrices o como algunos las llaman "arreglos multidimensionales" son una estructura de datos bastante similar a los vectores o arreglos. De hecho, una matriz no es más que una serie de vectores contenidos uno en el otro (u otros), es decir, una matriz es un vector cuyas posiciones son otros vectores. Hablemos con más detalle de esto para quedar más claros.

![15](image-14.png)

## void
Cuando se usa como un tipo de valor devuelto de función, la palabra clave void especifica que la función no devuelve ningún valor. Cuando se usa para la lista de parámetros de una función, void especifica que la función no toma ningún parámetro. 

# Funciones
Una función es un bloque de código que realiza alguna operación. Una función puede definir opcionalmente parámetros de entrada que permiten a los llamadores pasar argumentos a la función. Una función también puede devolver un valor como salida. Las funciones son útiles para encapsular las operaciones comunes en un solo bloque reutilizable, idealmente con un nombre que describa claramente lo que hace la función. 

![16](image-15.png)

# Estructuras
Las estructuras (también llamadas structs) son una forma de agrupar varias variables relacionadas en un mismo lugar.
Cada variable en la estructura se conoce como un miembro de la estructura.
A diferencia de una matriz , una estructura puede contener muchos tipos de datos diferentes: int, string, bool, etc.

![17](image-16.png)

# Ordenar (burbujas e inserción)
## Burbuja
El algoritmo de ordenación de burbuja es el algoritmo de ordenación más sencillo. Funciona intercambiando repetidamente los elementos adyacentes si están en el orden incorrecto. Se utiliza con frecuencia para introducir el concepto de ordenación y es especialmente adecuado para ordenar conjuntos de datos pequeños.
- Para ordenar un conjunto de datos utilizando el algoritmo de ordenación de burbuja, siga los pasos que se indican a continuación:
- Empieza comparando los dos primeros elementos . Si están en el orden incorrecto, intercámbialos .
Continúa este proceso para todos los elementos, moviéndote de izquierda a derecha . Tras la primera pasada, el elemento más grande quedará al final.
- En la siguiente pasada, omita el último elemento, ya que está ordenado, y repita los pasos anteriores. El segundo elemento más grande se moverá a la penúltima posición.
- Repita los pasos hasta que todo el array esté ordenado.

![18](image-17.png)

## Inserción
El algoritmo de ordenación por inserción es un algoritmo sencillo que funciona insertando iterativamente cada elemento de una lista desordenada en su posición correcta dentro de una parte ordenada de la lista. Es como ordenar cartas en la mano. Se dividen las cartas en dos grupos: las ordenadas y las desordenadas. Luego, se elige una carta del grupo desordenado y se coloca en el lugar correcto dentro del grupo ordenado.

- Comience con el segundo elemento, ya que se supone que el primero está ordenado.
- Compara el segundo elemento con el primero; si el segundo es menor, intercámbialos.
- Pasa al tercer elemento, compáralo con los dos primeros y colócalo en su posición correcta.
- Repita el proceso hasta que todo el array esté ordenado.

![19](image-18.png)




