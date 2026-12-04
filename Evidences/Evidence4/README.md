# Evidencia 4 – Rutas entre ciudades de Europa (TC1031)

Aplicación en C++ que lee `EuropeCities2026.csv`, valida los renglones, construye un grafo dirigido y ponderado y calcula la ruta más corta (km) y la más rápida (tiempo) en tren y en carro con Dijkstra.

## Estructura

```
Evidence4/
├── include/
│   ├── Utils.h            normalización de nombres, h:mm, enteros, alineación
│   ├── HashTable.h        tabla hash con encadenamiento (Horner base 31, rehash)
│   ├── MinHeap.h          min-heap propio (plantilla)
│   ├── MergeSort.h        Merge Sort propio con contador de comparaciones
│   ├── Graph.h            lista de adyacencias, BFS, DFS, Dijkstra
│   ├── Loader.h           lectura y validación del CSV, vector<Ruta>
│   └── HashExperiment.h   experimento B.3
├── src/
│   ├── Utils.cpp  HashTable.cpp  Graph.cpp  Loader.cpp  HashExperiment.cpp
│   ├── main.cpp           menú de la aplicación
│   └── tests.cpp          pruebas con un grafo pequeño hecho a mano + B.3
├── Makefile
├── EuropeCities2026.csv
├── output602-1.out … output602-4.out
├── ReflexEvidencia4.pdf
└── README.md
```

No se usan `map`, `unordered_map`, `set`, `unordered_set`, `multiset`, `priority_queue`, `make_heap`/`push_heap`/`pop_heap`, `std::sort` ni `std::stable_sort`. Solo `vector`, `string`, `list` y `queue`.

## Compilar y ejecutar

Requiere g++ con C++17.

```bash
make            # compila ./app y ./tests
./tests         # pruebas + experimento B.3 (lee EuropeCities2026.csv)
./app           # aplicación (por defecto lee EuropeCities2026.csv)
./app otro.csv  # con otro archivo
```

Sin `make`:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/Utils.cpp src/HashTable.cpp src/Graph.cpp src/Loader.cpp src/HashExperiment.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/Utils.cpp src/HashTable.cpp src/Graph.cpp src/Loader.cpp src/HashExperiment.cpp src/tests.cpp -o tests
```

Los archivos `output602-*.out` se generan en la carpeta desde donde se ejecuta `./app`.

## Menú

| Opción | Qué hace | Archivo |
|---|---|---|
| 1 | Ciudades en orden alfabético con Merge Sort (nombre normalizado; en empate, original). Pide tu predicción para Málaga y Östersund y muestra también la posición que tendrían si se compararan los bytes del nombre original. | `output602-1.out` |
| 2 | Lista de adyacencias en orden alfabético y estadísticas de la tabla hash. | `output602-2.out` |
| 3 | BFS (con nivel) y DFS en preorden desde una ciudad, más las no alcanzables. | `output602-3.out`, `output602-4.out` |
| 4 | Pide tu predicción y ejecuta Dijkstra 4 veces (tren/carro × km/minutos). | – |
| 5 | Salir | – |
| 6 | Experimento B.3: función polinomial vs. primer carácter. | – |

## Decisiones de diseño

- **Normalización:** la clave de la tabla hash es el nombre en minúsculas y sin acentos (Latin-1, Latin Extended-A y ș/ț del rumano). `Málaga`, `MALAGA` y `malaga` encuentran la misma ciudad. En pantalla y en los archivos se muestra el nombre original.
- **Validación:** un renglón se descarta por el primer motivo que cumpla, en este orden: número de campos, ciudades vacías o iguales, formato de tiempo/distancia, ningún medio, conexión repetida. Un medio con solo uno de sus dos campos se reporta como tiempo o distancia inválidos. Un renglón vacío también se reporta.
- **Tabla hash:** se inserta al final de la lista de cada casilla; después de cada inserción, si α > 0.75, rehash al primer primo ≥ 2m.
- **Dijkstra:** eliminación perezosa. Un vértice se marca como finalizado al **sacarlo** del heap. Una entrada que sale del heap con un vértice ya finalizado es un *pop descartado*. *Relajaciones* cuenta las aristas que mejoraron una distancia (cada una hace un push). El algoritmo se detiene cuando sale el destino. En empates del heap gana el índice menor, así que el resultado es determinista.
- **Recorridos:** una arista cuenta si existe por tren o por carro. Los vecinos se ordenan una sola vez al cargar (Merge Sort), así que BFS, DFS y la lista de adyacencias salen en orden alfabético.
- **Ciudad sin aristas de salida:** en la opción 2 se muestra como `Ciudad -> -`.

## Pruebas obligatorias (opción 4)

<!-- Pega aquí la salida de consola o capturas de cada caso. -->

### Lisboa → Helsinki
### Barcelona → Sevilla y Sevilla → Barcelona
### Madrid → Dubrovnik
### Madrid → Reykjavik
### Ciudad que solo aparece en un renglón inválido
### Pareja elegida: _____ → _____ (la más corta y la más rápida son diferentes)

## Recorridos entregados

Los archivos `output602-3.out` y `output602-4.out` corresponden a la ciudad de inicio: **_____**.

## Video

Enlace: 
