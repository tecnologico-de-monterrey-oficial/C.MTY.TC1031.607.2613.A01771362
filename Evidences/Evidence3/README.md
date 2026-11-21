# Evidencia 3 - Heaps, Heap Sort y BST sobre la bitácora de incidentes (C++17)

Aplicación de consola que lee la bitácora JSON de incidentes del SOC, valida cada registro y usa **estructuras propias** para:

1. Ordenar los incidentes por IP (numérica), fecha, hora y mensaje, de mayor a menor (**MaxHeap**) y de menor a mayor (**MinHeap**) con **Heap Sort**.
2. Obtener el **top 10 de IPs** con más incidentes (conteo con **BST** + selección con **MaxHeap**).
3. Consultar cuántas veces aparece **una IP** en el archivo con el **BST**.

No se usan `std::priority_queue`, `std::make_heap`/`push_heap`/`pop_heap`/`sort_heap`, `std::sort`/`stable_sort`, `std::set`, `std::map`, `std::multiset` ni `std::unordered_map`. `std::vector` se usa solo como almacenamiento. El JSON se lee con un lector propio (`include/JsonReader.h`), aprovechando que hay un objeto por línea; no se requieren bibliotecas externas.

## Compilación y ejecución

Situarse en la carpeta `Evidence3`:

```bash
mkdir -p output
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude src/main.cpp  -o output/app
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude src/tests.cpp -o output/tests
./output/tests      # pruebas de la Parte A + experimento del BST
./output/app        # menú interactivo
```

El programa busca la bitácora en `data/log608-3.json` o `data/log607-3.json`. También se puede pasar la ruta: `./output/app ruta/al/archivo.json`. Si no la encuentra, la pide.

Requisitos: g++ con soporte C++17 (macOS o Linux).

## Estructura de carpetas

```
Evidence3/
├── README.md
├── ReflexEvidencia3.pdf        documento de evidencia y reflexión
├── output608-1.out             salida opción 1 (MaxHeap, mayor a menor)
├── output608-2.out             salida opción 2 (MinHeap, menor a mayor)
├── data/                       bitácora JSON (7,309 objetos, 8 inválidos)
├── include/
│   ├── Heap.h                  Heap binario con comparador (MaxHeap / MinHeap)
│   ├── HeapSort.h              Heap Sort usando Heap
│   ├── BST.h                   BST con contador de apariciones
│   ├── Registro.h              struct Registro, orden y validaciones
│   └── JsonReader.h            lector JSON propio (un objeto por línea)
├── src/
│   ├── main.cpp                programa principal y menú
│   └── tests.cpp               pruebas con casos de borde
├── docs/
│   ├── pruebas_parteA.txt      salida de ./output/tests
│   └── ejecucion_completa.txt  corrida de las opciones 1-5
└── output/                     ejecutables (no se suben al repo)
```

## Estructuras (Parte A)

| Archivo | Operaciones | Complejidad |
|---|---|---|
| `Heap.h` — `Heap<T, Compare>`; alias `MaxHeap<T>` y `MinHeap<T>` | `push`, `pop`, `top`, `size`, `empty`, `height`, `comparisons` | push/pop O(log n), top O(1), height O(log n) |
| `Heap.h` — `siftUp` / `siftDown` (privados) | cada comparación incrementa un contador | O(log n) |
| `HeapSort.h` — `heapSort(v, cmp, stats)` | inserta todo y extrae uno por uno | O(n log n) en todos los casos, memoria O(n) |
| `BST.h` — `BST<Key>` | `insert`, `search` (contador + comparaciones), `size`, `height`, `inorder` | insert/search O(h): O(log n) promedio, O(n) peor |

`cmp(a, b) == true` significa que `a` debe quedar **más arriba** que `b`. Con `MayorPrimero` la clase es un MaxHeap; con `MenorPrimero`, un MinHeap. El *sift-down* compara a los dos hijos, elige el de mayor prioridad y solo intercambia si ese hijo tiene más prioridad que el padre.

**Orden de los registros:** IP menor (convertida a entero de 32 bits: `a·2²⁴ + b·2¹⁶ + c·2⁸ + d`), luego fecha (`AAAAMMDD`), luego hora (segundos), luego mensaje alfabético. Por eso `10.14.9.200 < 10.14.100.3`, aunque como texto sea al revés.

## Menú

1. **Ordenar de mayor a menor (MaxHeap)**: pide la predicción, ordena, verifica el orden y genera `output608-1.out`. Muestra tiempo, comparaciones, altura del heap y si la predicción coincidió. Para comprobar la predicción, repite el ordenamiento con el doble de registros y mide la razón de comparaciones (≈ 2.17×, "un poco más del doble").
2. **Ordenar de menor a mayor (MinHeap)**: igual, genera `output608-2.out`.
3. **Top 10 de IPs**: recorre el BST en inorden, mete cada par (IP, registros) en un MaxHeap (más registros primero; en empate, IP menor) y extrae 10. Avisa si hay empate en el lugar 10.
4. **Buscar IP**: valida el formato, busca en el BST y muestra el conteo (o que no hay registros), las comparaciones, la altura del BST y ⌈log₂ n⌉.
5. **Salir**.

Entradas inválidas (texto, opciones fuera de rango, IP mal escrita, fin de entrada) se rechazan sin terminar el programa.

## Resultados

- 7,309 leídos, 7,301 válidos, 8 inválidos (Feb 30, mes "Set", hora 25:10:03, IP 10.14.256.7, campo `ip` faltante, IP 10.14.12, mensaje vacío, Apr 31).
- Heap Sort: ~168,000 comparaciones, altura del heap 13, razón 2n/n ≈ 2.17.
- BST: 1,881 IPs distintas, altura 24 (⌈log₂ n⌉ = 11). Con las IPs insertadas ya ordenadas la altura sube a 1,881.
- Top 1: 192.168.4.17 (57). Empate en el lugar 10: 10.14.9.200 y 10.14.100.3 con 23; entra 10.14.9.200 por ser numéricamente menor.

## Uso de IA

Se usó Claude (Anthropic) como tutor. Yo escribí cada archivo en mi repositorio, lo compilé, corrí `tests.cpp` (49/49 pruebas) y estudié cada parte (sift-up, sift-down, comparación numérica de IPs, top 10 y altura del BST) para poder explicarla en el video, en caso de fallas se consultó para buscar posibles errores y poder implementar correctamente los algoritmos

Caso en que la IA me guío mal en `tests.cpp` al tener varios errores sugirió como solución `str(t.search(5, comps)) + " " + str(comps)` en una sola expresión. C++ no garantiza el orden en que se evalúan los operandos de `+`, así que `comps` se leyó **antes** de la búsqueda y la prueba falló (esperado 0, obtenido 99). Se detectó porque la prueba marcó FALLA; se corrigió guardando primero el resultado de `search` y leyendo `comps` después.

## Video explicativo

**Enlace:** 

Contenido (3–5 min, sin cortes): ejecución de las opciones 1 a 4 y explicación de (a) el sift-down, (b) la comparación numérica de IPs, (c) el top 10 con BST + Heap, (d) la altura del BST con IPs ordenadas.