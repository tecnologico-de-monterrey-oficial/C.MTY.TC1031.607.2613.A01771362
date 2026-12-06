# Evidencia 4 – Rutas entre ciudades de Europa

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
├── EuropeCities2026.csv
├── output602-1.out … output602-4.out
├── ReflexEvidencia4.pdf
└── README.md
```

No se usan `map`, `unordered_map`, `set`, `unordered_set`, `multiset`, `priority_queue`, `make_heap`/`push_heap`/`pop_heap`, `std::sort` ni `std::stable_sort`. Solo `vector`, `string`, `list` y `queue`.

## Compilar y ejecutar

Requiere g++ con C++17. Desde la carpeta `Evidence4`:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/Utils.cpp src/HashTable.cpp src/Graph.cpp src/Loader.cpp src/HashExperiment.cpp src/main.cpp -o app
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/Utils.cpp src/HashTable.cpp src/Graph.cpp src/Loader.cpp src/HashExperiment.cpp src/tests.cpp -o tests

./tests
./app
```

`./tests` corre las pruebas y el experimento B.3. `./app` abre el menú; por defecto lee `EuropeCities2026.csv` y acepta otra ruta como argumento (`./app otro.csv`).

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

## Carga del archivo

```
./app
```

```
Renglones descartados:
  Linea   44: origen y destino son la misma ciudad (Bern)
  Linea   55: tiempo en tren invalido ("1:75"), se esperaba h:mm con minutos de 00 a 59
  Linea   68: tiene 4 campos (se esperaban 6)
  Linea  103: ciudad de destino vacia
  Linea  118: distancia en tren invalida ("-170"), se esperaba un entero positivo
  Linea  191: conexion repetida Riga -> Tallinn (se conserva la primera)
  Linea  236: no trae datos de tren ni de carro

Renglones leidos      : 237
Renglones validos     : 230
Renglones descartados : 7
Ciudades              : 85
Conexiones (aristas)  : 230

Tabla hash (encadenamiento, polinomial base 31):
  m (casillas)        : 197
  n (ciudades)        : 85
  factor de carga a   : 0.431
  casillas vacias     : 127
  lista mas larga     : 3
  rehashes            : 4
```

Ciudades que aparecen solo en renglones inválidos (y por eso no existen en el grafo): **Geneva** (línea 55), **Graz** (línea 68) y **Vigo** (línea 118).

## Pruebas de las estructuras (`./tests`)

```
Utils
  [OK]    Málaga -> malaga
  [OK]    Östersund -> ostersund
  [OK]    Kraków -> krakow
  [OK]    Łódź -> lodz
  [OK]    ZÜRICH -> zurich
  [OK]    conserva espacios
  [OK]    3:19 = 199 min
  [OK]    27:05 = 1625 min (horas > 24)
  [OK]    3:60 es invalido
  [OK]    3:5 es invalido
  [OK]    x:10 es invalido
  [OK]    :10 es invalido
  [OK]    650 km valido
  [OK]    0 km invalido
  [OK]    -5 km invalido
  [OK]    12.5 km invalido
  [OK]    1625 min = 27:05

Tabla hash
  [OK]    h("ab") con m = 11 es 3
  [OK]    8 claves: m = 11, sin rehash (alfa = 0.727)
  [OK]    9a clave: alfa = 0.818 > 0.75, rehash a 23 (primo >= 22)
  [OK]    no inserta claves repetidas
  [OK]    todas las claves se encuentran despues del rehash
  [OK]    clave ausente -> -1
  [OK]    search regresa el numero de comparaciones
  [OK]    40 claves: m = 97 tras 3 rehashes (11 -> 23 -> 47 -> 97)

Min-heap y Merge Sort
  [OK]    el heap saca en orden 1 2 3 5 8 9
  [OK]    Merge Sort ordena 4 1 3 2
  [OK]    Merge Sort de 4 1 3 2 hace 5 comparaciones

Grafo, BFS, DFS y Dijkstra (grafo hecho a mano)
  [OK]    avila y Ávila son la misma
  [OK]    ciudad inexistente -> -1
  [OK]    el grafo es dirigido (Ávila->Bern existe, Bern->Ávila no)
  [OK]    vecinos de Ávila en orden alfabetico (Bern antes que Cádiz)
  [OK]    BFS desde Ávila
  [OK]    niveles: Dover = 2, Évora no alcanzable
  [OK]    DFS preorden desde Ávila
  [OK]    tren, mas corta: Ávila-Cádiz-Bern-Dover, 280 km, 3:10
  [OK]    contadores: 5 push, 5 pop, 1 descartado, 4 relajaciones
  [OK]    tren, mas rapida: Ávila-Bern-Dover, 3:00, 300 km (distinta)
  [OK]    carro, mas corta: Ávila-Bern-Dover, 240 km
  [OK]    Dover -> Ávila en tren: no hay ruta
  [OK]    Dover -> Ávila en carro: 10 km
  [OK]    Ávila -> Évora: no existe ninguna ruta

Lectura y validacion
  [OK]    9 renglones: 2 validos, 7 descartados
  [OK]    lineas reportadas con el encabezado como linea 1
  [OK]    solo Madrid y Málaga existen en el grafo
  [OK]    ciudades de renglones invalidos no existen
  [OK]    vector<Ruta> guarda solo los validos

Resultado: 47 pruebas OK, 0 fallidas

Experimento B.3 con EuropeCities2026.csv
Metrica                               Polinomial base 31       Primer caracter
------------------------------------------------------------------------------
m final                                              197                   197
n                                                     85                    85
factor de carga                                    0.431                 0.431
casillas vacias                                      127                   176
lista mas larga                                        3                    15
rehashes                                               4                     4
comparaciones prom. (exitosa)                      1.200                 3.647
```

## Pruebas obligatorias (opción 4)

### 1. Lisboa → Helsinki

Ruta larga: en tren, la ruta más corta (4,691 km, 15 tramos) y la más rápida (46:51 h, 14 tramos) son diferentes; en carro coinciden. El tren es más rápido que el carro.

```
Ciudad de origen: Lisboa
Ciudad de destino: Helsinki

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, tren o carro? (tren/carro): carro

De Lisboa a Helsinki:

--- Tren - mas corta (km) ---
Ruta      : Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki
Distancia : 4,691 km
Tiempo    : 63:50 h
Tramos    : 15
Dijkstra  : push 81, pop 78, pop descartados 2, relajaciones 80

--- Tren - mas rapida (tiempo) ---
Ruta      : Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
Distancia : 5,642 km
Tiempo    : 46:51 h
Tramos    : 14
Dijkstra  : push 82, pop 76, pop descartados 6, relajaciones 81

--- Carro - mas corta (km) ---
Ruta      : Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
Distancia : 5,207 km
Tiempo    : 55:57 h
Tramos    : 11
Dijkstra  : push 83, pop 80, pop descartados 3, relajaciones 82

--- Carro - mas rapida (tiempo) ---
Ruta      : Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
Distancia : 5,207 km
Tiempo    : 55:57 h
Tramos    : 11
Dijkstra  : push 82, pop 80, pop descartados 2, relajaciones 81

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta           4,691 km     63:50 h      15
Tren  - mas rapida          5,642 km     46:51 h      14
Carro - mas corta           5,207 km     55:57 h      11
Carro - mas rapida          5,207 km     55:57 h      11

En tren, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 951 km, pero la mas rapida ahorra 16:59 h.
En carro, la ruta mas corta y la mas rapida son la MISMA.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: predijiste "no"; resultado: son diferentes en al menos un medio (acertaste)
  Medio mas rapido: predijiste "carro"; resultado: tren (46:51 h) (no coincide)
```

### 2. Barcelona → Sevilla

```
Ciudad de origen: Barcelona
Ciudad de destino: Sevilla

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, tren o carro? (tren/carro): tren

De Barcelona a Sevilla:

--- Tren - mas corta (km) ---
Ruta      : Barcelona -> Sevilla
Distancia : 550 km
Tiempo    : 5:40 h
Tramos    : 1
Dijkstra  : push 10, pop 6, pop descartados 0, relajaciones 9

--- Tren - mas rapida (tiempo) ---
Ruta      : Barcelona -> Madrid -> Sevilla
Distancia : 1,099 km
Tiempo    : 5:20 h
Tramos    : 2
Dijkstra  : push 17, pop 7, pop descartados 0, relajaciones 16

--- Carro - mas corta (km) ---
Ruta      : Barcelona -> Sevilla
Distancia : 994 km
Tiempo    : 9:49 h
Tramos    : 1
Dijkstra  : push 22, pop 11, pop descartados 0, relajaciones 21

--- Carro - mas rapida (tiempo) ---
Ruta      : Barcelona -> Sevilla
Distancia : 994 km
Tiempo    : 9:49 h
Tramos    : 1
Dijkstra  : push 18, pop 9, pop descartados 1, relajaciones 17

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta             550 km      5:40 h       1
Tren  - mas rapida          1,099 km      5:20 h       2
Carro - mas corta             994 km      9:49 h       1
Carro - mas rapida            994 km      9:49 h       1

En tren, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 549 km, pero la mas rapida ahorra 0:20 h.
En carro, la ruta mas corta y la mas rapida son la MISMA.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: predijiste "no"; resultado: son diferentes en al menos un medio (acertaste)
  Medio mas rapido: predijiste "tren"; resultado: tren (5:20 h) (acertaste)
```

### 3. Sevilla → Barcelona

El grafo es dirigido: cada sentido tiene sus propios tiempos. En carro, Sevilla → Madrid → Barcelona tarda 2:55 + 6:25 = 9:20 h y le gana al directo (10:16 h). En sentido contrario Barcelona → Madrid tarda 7:11 h, así que pasar por Madrid tarda 10:06 h y gana el directo (9:49 h).

```
Ciudad de origen: Sevilla
Ciudad de destino: Barcelona

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): si
  Que sera mas rapido, tren o carro? (tren/carro): carro

De Sevilla a Barcelona:

--- Tren - mas corta (km) ---
Ruta      : Sevilla -> Barcelona
Distancia : 550 km
Tiempo    : 5:40 h
Tramos    : 1
Dijkstra  : push 12, pop 5, pop descartados 0, relajaciones 11

--- Tren - mas rapida (tiempo) ---
Ruta      : Sevilla -> Madrid -> Barcelona
Distancia : 1,099 km
Tiempo    : 5:05 h
Tramos    : 2
Dijkstra  : push 11, pop 3, pop descartados 0, relajaciones 10

--- Carro - mas corta (km) ---
Ruta      : Sevilla -> Barcelona
Distancia : 993 km
Tiempo    : 10:16 h
Tramos    : 1
Dijkstra  : push 12, pop 11, pop descartados 0, relajaciones 11

--- Carro - mas rapida (tiempo) ---
Ruta      : Sevilla -> Madrid -> Barcelona
Distancia : 1,056 km
Tiempo    : 9:20 h
Tramos    : 2
Dijkstra  : push 13, pop 10, pop descartados 0, relajaciones 12

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta             550 km      5:40 h       1
Tren  - mas rapida          1,099 km      5:05 h       2
Carro - mas corta             993 km     10:16 h       1
Carro - mas rapida          1,056 km      9:20 h       2

En tren, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 549 km, pero la mas rapida ahorra 0:35 h.
En carro, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 63 km, pero la mas rapida ahorra 0:56 h.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: predijiste "si"; resultado: son diferentes en al menos un medio (no coincide)
  Medio mas rapido: predijiste "carro"; resultado: tren (5:05 h) (no coincide)
```

### 4. Madrid → Dubrovnik

A Dubrovnik solo se llega en carro (Split → Dubrovnik no tiene tren), así que no hay ruta en tren.

```
Ciudad de origen: Madrid
Ciudad de destino: Dubrovnik

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): no
  Que sera mas rapido, tren o carro? (tren/carro): carro

De Madrid a Dubrovnik:

--- Tren - mas corta (km) ---
No hay ruta en tren de Madrid a Dubrovnik.
Dijkstra  : push 83, pop 83, pop descartados 2, relajaciones 82

--- Tren - mas rapida (tiempo) ---
No hay ruta en tren de Madrid a Dubrovnik.
Dijkstra  : push 87, pop 87, pop descartados 6, relajaciones 86

--- Carro - mas corta (km) ---
Ruta      : Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
Distancia : 2,719 km
Tiempo    : 32:22 h
Tramos    : 10
Dijkstra  : push 63, pop 57, pop descartados 2, relajaciones 62

--- Carro - mas rapida (tiempo) ---
Ruta      : Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
Distancia : 2,719 km
Tiempo    : 32:22 h
Tramos    : 10
Dijkstra  : push 66, pop 58, pop descartados 1, relajaciones 65

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta           sin ruta
Tren  - mas rapida          sin ruta
Carro - mas corta           2,719 km     32:22 h      10
Carro - mas rapida          2,719 km     32:22 h      10

En carro, la ruta mas corta y la mas rapida son la MISMA.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: predijiste "no"; resultado: son la misma en cada medio con ruta (no coincide)
  Medio mas rapido: predijiste "carro"; resultado: carro (32:22 h) (acertaste)
```

### 5. Madrid → Reykjavik

Reykjavik, Akureyri y Höfn forman un grupo aislado: no hay ninguna conexión desde el continente, ni en tren ni en carro.

```
Ciudad de origen: Madrid
Ciudad de destino: Reykjavik

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): si
  Que sera mas rapido, tren o carro? (tren/carro): carro

De Madrid a Reykjavik:

--- Tren - mas corta (km) ---
No hay ruta en tren de Madrid a Reykjavik.
Dijkstra  : push 83, pop 83, pop descartados 2, relajaciones 82

--- Tren - mas rapida (tiempo) ---
No hay ruta en tren de Madrid a Reykjavik.
Dijkstra  : push 87, pop 87, pop descartados 6, relajaciones 86

--- Carro - mas corta (km) ---
No hay ruta en carro de Madrid a Reykjavik.
Dijkstra  : push 85, pop 85, pop descartados 3, relajaciones 84

--- Carro - mas rapida (tiempo) ---
No hay ruta en carro de Madrid a Reykjavik.
Dijkstra  : push 83, pop 83, pop descartados 1, relajaciones 82

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta           sin ruta
Tren  - mas rapida          sin ruta
Carro - mas corta           sin ruta
Carro - mas rapida          sin ruta


Tu prediccion contra el resultado:
  No existe ninguna ruta entre estas ciudades, ni en tren ni en carro.
```

### 6. Ciudad que solo aparece en un renglón inválido: Geneva

Geneva solo aparece en la línea 55 (`Lyon,Geneva,1:75,150,1:40,151`), que se descartó por el tiempo `1:75`.

```
Ciudad de origen: Geneva
  La ciudad de origen "Geneva" no existe en el grafo. Intenta de nuevo.
```

### 7. Pareja elegida: Barcelona → Madrid

La ruta más corta y la más rápida son diferentes **en los dos medios**: en tren la más corta va por Valencia (619 km) y la más rápida es la directa (2:45 h); en carro es al revés (directa 623 km; por Valencia 7:08 h).

```
Ciudad de origen: Barcelona
Ciudad de destino: Madrid

Prediccion (antes de calcular):
  La ruta mas corta y la mas rapida seran la misma? (si/no): si
  Que sera mas rapido, tren o carro? (tren/carro): tren

De Barcelona a Madrid:

--- Tren - mas corta (km) ---
Ruta      : Barcelona -> Valencia -> Madrid
Distancia : 619 km
Tiempo    : 5:50 h
Tramos    : 2
Dijkstra  : push 11, pop 7, pop descartados 0, relajaciones 10

--- Tren - mas rapida (tiempo) ---
Ruta      : Barcelona -> Madrid
Distancia : 625 km
Tiempo    : 2:45 h
Tramos    : 1
Dijkstra  : push 6, pop 3, pop descartados 0, relajaciones 5

--- Carro - mas corta (km) ---
Ruta      : Barcelona -> Madrid
Distancia : 623 km
Tiempo    : 7:11 h
Tramos    : 1
Dijkstra  : push 8, pop 5, pop descartados 0, relajaciones 7

--- Carro - mas rapida (tiempo) ---
Ruta      : Barcelona -> Valencia -> Madrid
Distancia : 699 km
Tiempo    : 7:08 h
Tramos    : 2
Dijkstra  : push 9, pop 5, pop descartados 0, relajaciones 8

Resumen
                           Distancia      Tiempo  Tramos
--------------------------------------------------------
Tren  - mas corta             619 km      5:50 h       2
Tren  - mas rapida            625 km      2:45 h       1
Carro - mas corta             623 km      7:11 h       1
Carro - mas rapida            699 km      7:08 h       2

En tren, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 6 km, pero la mas rapida ahorra 3:05 h.
En carro, la ruta mas corta y la mas rapida son DIFERENTES: la mas corta ahorra 76 km, pero la mas rapida ahorra 0:03 h.

Tu prediccion contra el resultado:
  Misma ruta corta y rapida: predijiste "si"; resultado: son diferentes en al menos un medio (no coincide)
  Medio mas rapido: predijiste "tren"; resultado: tren (2:45 h) (acertaste)
```

## Experimento B.3

| Métrica | Polinomial base 31 | Primer carácter |
|---|---|---|
| m final | 197 | 197 |
| α | 0.431 | 0.431 |
| Casillas vacías | 127 | 176 |
| Lista más larga | 3 | 15 |
| Comparaciones promedio (búsqueda exitosa) | 1.200 | 3.647 |

Predicción: lista más larga de 3 con la polinomial y de 10 con el primer carácter. Resultado: 3 y 15.

## Recorridos entregados

`output602-3.out` (BFS) y `output602-4.out` (DFS) corresponden a la ciudad de inicio **Madrid**. Se visitan 82 de 85 ciudades; no alcanzables: Akureyri, Höfn, Reykjavik.

## Video

Enlace: https://youtu.be/LPKw-QFNZbw

