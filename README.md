# Entrega Advent of Code 2026 (PRA)

Soluciones en C++ de los días **1 a 8 y 12**, con sus dos partes cuando las hay (el día 12 es una única parte).
En esta entrega no están los días 9, 10 y 11.

> El uso de herramientas de IA generativa está documentado en `README.txt`.

## Contenido de la entrega

| Fichero | Descripción |
| --- | --- |
| `README.md` | Este fichero |
| `README.txt` | Declaración de uso de IA generativa y prompts principales |
| `Primerdia.cpp`, `Primerdia-2.cpp` | Día 1, partes 1 y 2 |
| `Dia2.cpp`, `Dia2-2.cpp` | Día 2, partes 1 y 2 |
| `Dia3.cpp`, `Dia3-2.cpp` | Día 3, partes 1 y 2 |
| `Dia4.cpp`, `Dia4-2.cpp` | Día 4, partes 1 y 2 |
| `Dia5.cpp`, `Dia5-2.cpp` | Día 5, partes 1 y 2 |
| `dia6_sol.cpp`, `parte2.cpp` | Día 6, parte 1 y parte 2 (`parte2.cpp` es la parte 2 del día 6) |
| `dia7-pt1-sol.cpp`, `dia7-pt2-sol.cpp` | Día 7, partes 1 y 2 |
| `dia8-pt1-sol.cpp`, `dia8-pt2-sol.cpp` | Día 8, partes 1 y 2 |
| `day12.cpp` | Día 12 |

## Técnicas y estructuras de datos por día

| Día | Parte | Técnica / estructura de datos |
| --- | --- | --- |
| 1 | 1 | **Tabla hash** (`unordered_map`) para contar frecuencias y **ordenación** por frecuencia descendente (los 3 más repetidos). |
| 1 | 2 | Igual que la parte 1, pero ordenando por frecuencia ascendente (los 3 menos repetidos). |
| 2 | 1 | **Simulación** con aritmética modular (círculo de 6 colores, `mód 6`). |
| 2 | 2 | **Programación dinámica con memoización** (`map` de estados `(posición, restantes)`) y **recursión** con vuelta atrás para maximizar la distancia. |
| 3 | 1 | **Búsqueda exhaustiva** sobre la cuadrícula: para cada esquina `#` y cada lado `d` se comprueban las otras tres esquinas. |
| 3 | 2 | **Geometría con vectores**: para cada par de puntos se calculan los otros dos vértices del cuadrado rotado y se divide entre 4 para no contar repetidos. |
| 4 | 1 | **Fuerza bruta** sobre el periodo `L` (de menor a mayor), comprobando por **clases de residuos** módulo `L` que no haya colores contradictorios. |
| 4 | 2 | La misma función de periodo mínimo, aplicada a la cadena completa concatenada. |
| 5 | 1 | **Enumeración exhaustiva** de pulsaciones (hasta 3 botones) y **conjunto** (`set`) para quedarse con valores distintos. |
| 5 | 2 | **Búsqueda en anchura (BFS)** sobre el grafo de estados 0..9999, con un vector de visitados. |
| 6 | 1 | **Grafos** con listas de adyacencia (`unordered_map` + `unordered_set`) y **BFS** desde las 4 esquinas para encontrar el nodo equidistante (el centro). |
| 6 | 2 | **BFS** desde dos esquinas para obtener coordenadas locales de la cuadrícula y **transformación afín** resuelta a partir de 3 puntos conocidos. |
| 7 | 1 | **Recursión con memoización** y detección de ciclos (conjunto de nodos en visita). |
| 7 | 2 | **Sistema de ecuaciones lineales** resuelto por **eliminación de Gauss-Jordan**. |
| 8 | 1 | **Simulación iterativa**: se construye la cadena paso a paso. |
| 8 | 2 | **Recursión** que calcula la letra de la posición pedida sin construir la cadena entera. |
| 12 | única | **Recursión + programación dinámica** por nivel y tipo de sala. Caso base con **BFS** dentro de cada sala y paso recursivo con **Dijkstra** sobre los bloques hijos (divide y vencerás). |

## Motivación personal

| Día | Motivación |
| --- | --- |
| 1 | Es un buen punto de partida para practicar las tablas hash (contar frecuencias con `unordered_map`) y la ordenación, que son estructuras básicas de la asignatura. |
| 2 | Permite ver cómo la memoización convierte una recursión exponencial en una solución eficiente, y comparar la versión simple (parte 1) con la de programación dinámica (parte 2). |
| 3 | Es un problema geométrico donde se nota la diferencia entre fuerza bruta y una solución más inteligente con vectores. |
| 4 | Sirve para razonar sobre periodos y restos módulo `L`, y para practicar la comprobación de propiedades sobre cadenas. |
| 5 | Es un caso claro de modelar un problema como un grafo de estados y resolverlo con BFS, lo que enlaza con el tema de grafos. |
| 6 | Combina grafos con listas de adyacencia y BFS en una cuadrícula, y la parte 2 obliga a pensar en coordenadas y transformaciones. |
| 7 | Mezcla recursión con memoización y álgebra lineal (Gauss-Jordan), dos técnicas muy distintas en un mismo día. |
| 8 | Permite comparar construir un resultado completo con calcular solo la posición pedida, que es una idea importante de eficiencia. |
| 12 | Es el problema más completo del calendario: reúne recursión, programación dinámica, BFS y Dijkstra, y era un reto para aplicar varias técnicas a la vez. |

## Cómo compilar

Desde la carpeta de la entrega, en el terminal (bash). Cada programa se compila con una sola orden:

```bash
g++ -O2 -std=c++17 -o dia1_parte1 Primerdia.cpp
g++ -O2 -std=c++17 -o dia1_parte2 Primerdia-2.cpp
g++ -O2 -std=c++17 -o dia2_parte1 Dia2.cpp
g++ -O2 -std=c++17 -o dia2_parte2 Dia2-2.cpp
g++ -O2 -std=c++17 -o dia3_parte1 Dia3.cpp
g++ -O2 -std=c++17 -o dia3_parte2 Dia3-2.cpp
g++ -O2 -std=c++17 -o dia4_parte1 Dia4.cpp
g++ -O2 -std=c++17 -o dia4_parte2 Dia4-2.cpp
g++ -O2 -std=c++17 -o dia5_parte1 Dia5.cpp
g++ -O2 -std=c++17 -o dia5_parte2 Dia5-2.cpp
g++ -O2 -std=c++17 -o dia6_parte1 dia6_sol.cpp
g++ -O2 -std=c++17 -o dia6_parte2 parte2.cpp
g++ -O2 -std=c++17 -o dia7_parte1 dia7-pt1-sol.cpp
g++ -O2 -std=c++17 -o dia7_parte2 dia7-pt2-sol.cpp
g++ -O2 -std=c++17 -o dia8_parte1 dia8-pt1-sol.cpp
g++ -O2 -std=c++17 -o dia8_parte2 dia8-pt2-sol.cpp
g++ -O2 -std=c++17 -o dia12 day12.cpp
```

## Cómo ejecutar

Los programas leen su fichero de entrada desde la carpeta en la que se ejecutan, salvo el día 12, que lo lee por la entrada estándar.

| Programa | Fichero de entrada | Ejecución |
| --- | --- | --- |
| `dia1_parte1`, `dia1_parte2` | `print.txt` | `./dia1_parte1` |
| `dia2_parte1`, `dia2_parte2` | `Text.txt` | `./dia2_parte1` |
| `dia3_parte1`, `dia3_parte2` | `Square.txt` | `./dia3_parte1` |
| `dia4_parte1`, `dia4_parte2` | `4.txt` | `./dia4_parte1` |
| `dia5_parte1`, `dia5_parte2` | `Microondas.txt` | `./dia5_parte1` |
| `dia6_parte1`, `dia6_parte2` | `input.txt` | `./dia6_parte1` |
| `dia7_parte1`, `dia7_parte2` | `input.txt` | `./dia7_parte1` |
| `dia8_parte1`, `dia8_parte2` | ninguno (los datos están en el código) | `./dia8_parte1` |
| `dia12` | `input.txt` por la entrada estándar | `./dia12 < input.txt` |
