# Proyecto 01 — Colonización Estelar: Cápsulas y Cristales

El enunciado está en `proyecto.pdf`.

## Correr

```bash
make            # compila src/*.cpp y deja ./estelar
make jugar      # compila y entra al juego
make calificar  # corre los casos de calificador/casos.json
make limpiar
```

Hace falta `g++` con C++17 y `python3`.

| Ruta | Qué es |
|---|---|
| `src/main.cpp` | esqueleto con el menú repartido y los cuerpos vacíos |
| `src/bytes.h`, `src/bytes.cpp` | `ponEntero` y `leeEntero`. Lo único que viene resuelto |
| `datos/puzzles.txt` | tres puzzles |
| `datos/puzzles_alt.txt` | otros dos, con otras medidas. El calificador prueba con los dos |
| `casos/*.guion` | guiones: un comando por línea, para probar sin teclear |
| `casos/05_tabla_desordenada.bin` | un leaderboard que viene fuera de orden a propósito |
| `casos/11_tabla_otra.bin` | otro, con otros nombres. También se prueba con los dos |
| `casos/13_version_futura.bin` | versión 2: su programa tiene que rechazarlo (§6.2) |
| `casos/14_bandera_rara.bin` | bandera desconocida: tiene que cargarlo igual (§6.2) |
| `casos/15_firma_rota.bin` | no empieza por `CELB`: rechazar |
| `calificador/` | el calificador y sus casos, para correrlo local |
| `calificador/fugas.cpp` | cuenta los `new[]` contra los `delete[]`. El calificador lo compila junto al suyo |
| `estrategia.md` | lo escriben ustedes, §8 del enunciado |

## Probar

`make jugar` entra al juego y se juega a mano: el tablero se redibuja en cada
turno y las órdenes son las de §2.4. Jueguen un puzzle completo antes de
programar la verificación; las tres reglas se entienden mejor peleándolas.

Si se traban, `casos/01_solucion.guion` trae una solución de Nebula Odyssey y
`casos/02_solucion_chico.guion` una de Cosmic Voyage. Son las coordenadas, una
por línea.

Para probar sin teclear hay guiones. Un guion es lo que teclearían, un comando
por línea, y se le pasa por la entrada:

```
$ ./estelar < casos/01_solucion.guion
$ ./estelar < casos/03_infracciones.guion
```

Para ver los bytes que quedaron:

```
$ ./estelar < casos/02_solucion_chico.guion
$ od -A d -t x1 leaderboard.bin
```

Para ver cómo se muestra un leaderboard que viene desordenado:

```
$ cp casos/05_tabla_desordenada.bin leaderboard.bin
$ ./estelar < casos/07_solo_tabla.guion
```

El calificador corre la opción 1 sobre los dos archivos de puzzles, y la opción
3 sobre los dos `.bin`. Imprimir los nombres de memoria acierta uno y falla el
otro.

El formato exacto de las líneas que lee el calificador está en §5.3 del
enunciado, y los seis avisos en §2.4.

## La nota

Cada `push` la calcula. Queda en el pull request de retroalimentación del
repositorio, y el detalle en **Actions**. Los ocho criterios están en §7 del
enunciado.

**Es tentativa.** La definitiva la ponen el profesor y la monitora, que además
miran el código, los commits, los documentos y la defensa.

---

## Integrantes

- Nombre, código
- Nombre, código

## AI Usage Statement

<!-- Herramienta, cuándo, prompt exacto, qué usaron, qué corrigieron.
     Si no usaron IA, díganlo aquí. -->
