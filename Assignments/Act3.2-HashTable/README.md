# Tablas hash: encadenamiento vs. sondeo lineal

Las 28 matrículas de `Students.csv` se guardan en dos tablas hash que resuelven las colisiones de forma distinta, se les dan altas y bajas, y se comparan sus estadísticas y varias funciones hash.

## Archivos

| Archivo | Contenido |
|---|---|
| `Hash.h` | `h(k) = número mod m`, polinomial base 31 (con la A) y la función propia |
| `TablaEncadenamiento.h` | `vector<list<string>>`: insertar (rechaza repetidas), buscar, eliminar, imprimir, estadísticas, rehash |
| `TablaSondeoLineal.h` | Arreglo de `Casilla {matricula, estado}` con estados `VACIA / OCUPADA / BORRADA`, modo sin lápidas |
| `main.cpp` | Lee el CSV, ejecuta el escenario de 6 pasos y genera la tabla de funciones hash |
| `encadenamiento.out`, `sondeo.out` | Resultado de cada paso (también sale en pantalla) |
| `comparacion_hash.out` | Tabla de comparación de funciones hash |

No se usa `unordered_map`, `unordered_set`, `map` ni `set`.

## Compilar y ejecutar

```bash
g++ -std=c++17 -Wall -O2 main.cpp -o hash
./hash                 # lee Students.csv de la carpeta actual
./hash otro.csv        # o el archivo que se indique
```

En Windows: `g++ -std=c++17 -Wall -O2 main.cpp -o hash.exe` y luego `hash.exe`.

## Cómo se cuenta

- **Comparación (encadenamiento):** cada matrícula de la lista que se compara con la buscada. Una lista vacía cuesta 0. Insertar cuesta lo mismo que buscar (se revisa la lista para rechazar repetidas).
- **Sondeo (sondeo lineal):** cada casilla revisada, incluida la `VACIA` donde termina una búsqueda sin éxito.
- **Colisiones:**
  - Encadenamiento: matrículas que llegaron a una lista que ya tenía algo, es decir `n − casillas no vacías`.
  - Sondeo: matrículas que no quedaron en su casilla `h` (se tuvieron que recorrer).
- **Bloque más largo (sondeo):** casillas consecutivas `OCUPADA` o `BORRADA`, tratando la tabla como circular.
- **Promedio de búsqueda exitosa:** se busca cada matrícula que está en la tabla y se promedian las comparaciones o sondeos.

## Decisiones de implementación

- **Bajas en sondeo:** `eliminar` marca la casilla como `BORRADA`. `buscar` pasa sobre las `BORRADA` y solo se detiene en una `VACIA` (o al dar la vuelta completa).
- **Modo sin lápidas:** `TablaSondeoLineal(m, h, true)`. Ahí `eliminar` deja la casilla `VACIA`. Solo se usa para comparar en el paso 3.
- **Altas en sondeo:** `insertar` recuerda la primera `BORRADA` que encuentra, pero sigue sondeando hasta una `VACIA`. Si en ese camino aparece la misma matrícula, la rechaza. Si no aparece, la pone en la primera lápida (o en la `VACIA` si no hubo lápida).
- **Rehash:** crea una tabla de tamaño `nuevoM` y reinserta recorriendo la tabla vieja de la casilla 0 a la m−1 (en encadenamiento, cada lista de principio a fin). Las lápidas no se copian.

---

## Escenario: predicciones y resultados

### Paso 1: cargar con m = 31

**Predicción:** el sondeo lineal tendrá peor promedio de búsqueda. Con α = 28/31 ≈ 0.90 casi no quedan casillas vacías, y en sondeo lineal las colisiones se acumulan en bloques (agrupamiento primario): cuando una matrícula choca, ocupa la casilla de al lado y eso hace que choquen también las que tenían su `h` ahí. En encadenamiento una colisión solo alarga su propia lista.

**Resultado:** se cumplió.

| | Vacías | Colisiones | Lista / bloque más largo | Promedio búsqueda exitosa |
|---|---|---|---|---|
| Encadenamiento | 14 | 11 | lista de 4 (casilla 5) | 1.54 comparaciones |
| Sondeo lineal | 3 | 13 | bloque de 26 (casillas 4 a 29) | 2.82 sondeos |

### Paso 2: bajas de A01287161, A01287044 y A00844802

Encadenamiento quita los nodos de las listas 10, 17 y 21. Sondeo deja `BORRADA` en las casillas 10, 17 y 21. En el modo sin lápidas esas mismas casillas quedan `VACIA`.

### Paso 3: búsquedas

**Predicción (sin lápidas):** fallan las 5 matrículas inscritas. Al vaciar las casillas 10, 17 y 21, el bloque de 26 se parte. Una búsqueda falla si entre su `h` y la casilla donde quedó la matrícula hay una de esas tres:

- A01724225: h = 5, está en 11 y pasa por 10.
- A00846007: h = 17, está en 18 y empieza en 17.
- A00844457: h = 17, está en 28 y empieza en 17.
- A00845422: h = 21, está en 24 y empieza en 21.
- A00843645: h = 11, está en 19 y pasa por 17.

A01287161 ya no está, así que esa búsqueda tiene que fallar con o sin lápidas.

**Resultado:**

| Matrícula | h | Encadenamiento | Sondeo con lápidas | Sondeo sin lápidas |
|---|---|---|---|---|
| A01724225 | 5 | encontrada, 4 comp. | encontrada en [11], 7 sondeos | **no encontrada**, 6 sondeos |
| A00846007 | 17 | encontrada, 1 comp. | encontrada en [18], 2 sondeos | **no encontrada**, 1 sondeo |
| A00844457 | 17 | encontrada, 2 comp. | encontrada en [28], 12 sondeos | **no encontrada**, 1 sondeo |
| A00845422 | 21 | encontrada, 1 comp. | encontrada en [24], 4 sondeos | **no encontrada**, 1 sondeo |
| A00843645 | 11 | encontrada, 1 comp. | encontrada en [19], 9 sondeos | **no encontrada**, 7 sondeos |
| A01287161 | 10 | no encontrada, 0 comp. | no encontrada, 21 sondeos | no encontrada, 1 sondeo |

Fallan **5 de 5** búsquedas de alumnos inscritos sin lápidas, como se predijo.

### Paso 4: altas

| Matrícula | h | Encadenamiento | Sondeo lineal |
|---|---|---|---|
| A00846007 | 17 | rechazada (ya está en la lista 17), 1 comp. | rechazada (ya está en [18]), 2 sondeos |
| A01700026 | 17 | insertada en la lista 17, 2 comp. | insertada en [17] (reutiliza la lápida), 14 sondeos |
| A01287161 | 10 | insertada en la lista 10, 0 comp. | insertada en [10] (reutiliza la lápida), 21 sondeos |
| A01700009 | 0 | insertada en la lista 0, 0 comp. | insertada en [0], 1 sondeo |

En sondeo, A01700026 y A01287161 cuestan 14 y 21 sondeos aunque quedan en su propia casilla `h`. Insertar tiene que llegar hasta una `VACIA` para confirmar que no son repetidas, y en este caso eso significa atravesar casi todo el bloque.

### Paso 5: estadísticas (mismo número de alumnos, n = 28)

| | Paso 1 | Paso 5 |
|---|---|---|
| Encadenamiento: promedio | 1.54 | **1.50** |
| Encadenamiento: vacías / colisiones | 14 / 11 | 13 / 10 |
| Sondeo: promedio | 2.82 | **2.82** |
| Sondeo: vacías / borradas | 3 / 0 | 2 / 1 |

- **Encadenamiento** mejoró un poco. Las bajas sacaron a A01287044, que iba al frente de la lista 17, y la nueva A01700026 entró al final de esa lista. Además, A01700009 quedó sola en la lista 0, que estaba vacía.
- **Sondeo** quedó igual en promedio, pero la tabla está peor. Ahora hay una sola casilla `VACIA` menos y una lápida que nunca desaparece (la 21). El bloque sigue midiendo 26, y cualquier búsqueda sin éxito que caiga en él lo recorre completo. El promedio de búsqueda exitosa no detecta este deterioro.

### Paso 6: rehash a m = 67

| | Vacías | Colisiones | Lista / bloque más largo | Promedio búsqueda exitosa |
|---|---|---|---|---|
| Encadenamiento | 42 | 3 | lista de 2 | 1.11 comparaciones |
| Sondeo lineal | 39 | 3 | bloque de 4 | 1.18 sondeos |

La lápida de la casilla 21 desapareció, y con α ≈ 0.42 las dos tablas quedan casi en una comparación o sondeo por búsqueda.

---

## Función hash propia

**Idea:** primero mezclar los bits del número de la matrícula y después aplicar `mod m`. Uso el finalizador `fmix64` de MurmurHash3: tres rondas de `k ^= k >> 33` y multiplicaciones por constantes impares grandes. Así cada dígito de la matrícula afecta a todos los bits del resultado.

Por qué puede ser mejor que `número mod m`:

1. Las matrículas del grupo no son aleatorias. Vienen en bloques casi consecutivos (A00843…, A00844…, A00845…, A01287…, A01771…). Con `mod m` el resultado depende del patrón exacto entre esos números y m. Con la mezcla, dos matrículas casi iguales caen en casillas sin relación.
2. No depende de que m sea primo ni de que m no divida a ninguna base. Es justo lo que hace fallar a la polinomial con m = 31.

**Predicción para la polinomial base 31 con m = 31:** muy mala. Con el método de Horner, `h = (h·31 + c) mod 31`, y el término `h·31` vale 0 mod 31 en cada paso. Todo lo anterior se borra y solo queda el último carácter: `h = código ASCII del último dígito mod 31`. Los dígitos '0' a '9' son 48 a 57, así que solo se pueden usar las casillas 17 a 26: 10 de 31.

**Resultado (sin bajas):**

| Función | m | Vacías | Lista más larga | Bloque más largo |
|---|---|---|---|---|
| h(k) = número mod m | 31 | 14 | 4 | 26 |
| h(k) = número mod m | 67 | 42 | 2 | 4 |
| Polinomial base 31 (con la A) | 31 | **21** | **7** | **28** |
| Polinomial base 31 (con la A) | 67 | 42 | 2 | 6 |
| La mía (fmix64, luego mod m) | 31 | **10** | **2** | 21 |
| La mía (fmix64, luego mod m) | 67 | 45 | 2 | 5 |

Vacías y lista más larga son de encadenamiento; bloque más largo es de sondeo lineal. Los promedios de búsqueda exitosa están en `comparacion_hash.out`:

| Función | m | Promedio encadenamiento | Promedio sondeo |
|---|---|---|---|
| número mod m | 31 | 1.54 | 2.82 |
| número mod m | 67 | 1.11 | 1.18 |
| polinomial 31 | 31 | 2.54 | 10.68 |
| polinomial 31 | 67 | 1.11 | 1.11 |
| la mía | 31 | 1.25 | 3.18 |
| la mía | 67 | 1.21 | 1.39 |

**Lectura de la tabla:**

- La polinomial con m = 31 se comportó como se predijo: exactamente 10 casillas ocupadas (17 a 26), listas de hasta 7 y un bloque de 28 en sondeo (todas las matrículas pegadas). Un promedio de 10.68 sondeos equivale a buscar en una lista. Con m = 67 funciona bien porque 31 ya no es múltiplo de m y todos los caracteres vuelven a contar.
- **La mía con m = 31** es la mejor en encadenamiento: menos vacías (10), ninguna lista de más de 2 y el mejor promedio (1.25). En sondeo acorta el bloque más largo (21 contra 26), pero su promedio sale un poco peor (3.18 contra 2.82). Con α = 0.90 cualquier función deja bloques enormes, y en ese caso el costo depende más del orden de inserción que del reparto.
- **Con m = 67, `mod m` resultó mejor que la mía** (42 vacías contra 45). No es casualidad. Como las matrículas vienen en rangos consecutivos, `número mod 67` reparte números consecutivos en casillas consecutivas distintas, y eso es un reparto *mejor que aleatorio*. Una función que imita al azar no puede aprovechar ese patrón. Con 28 llaves al azar en 67 casillas se esperan ≈ 67·(66/67)²⁸ ≈ 44 vacías, y la mía quedó cerca de eso.
- **Conclusión:** la mía es más *robusta* porque no se rompe con ningún m. `mod m` con m primo es muy buena *para estos datos*, pero depende de suposiciones sobre las llaves y sobre m.

---

## Preguntas

**1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?**

En sondeo lineal, que una matrícula esté en la casilla 28 aunque su `h` sea 17 solo se sabe siguiendo el camino 17, 18, 19… La regla de búsqueda es "si encuentro una `VACIA`, la llave no está, porque al insertarla la habría puesto ahí". Si una baja deja la casilla `VACIA`, se corta el camino de todas las matrículas que pasaron por ella al insertarse, y la búsqueda se detiene antes de llegar. En el paso 3 las bajas vaciaron 10, 17 y 21, y las 5 matrículas inscritas tenían alguna de esas casillas en su camino. La lápida dice "aquí hubo algo, sigue buscando".

En encadenamiento cada matrícula vive en la lista de su propia casilla `h` y nunca ocupa la casilla de otra. Quitar un nodo no cambia en qué lista están las demás, así que no hay caminos que se puedan cortar.

**2. En el paso 3, buscar A01287161 (dada de baja) cuesta 21 sondeos. ¿Por qué? ¿Qué pasaría con cientos de bajas?**

Su `h` es 10, que está dentro del bloque de 26 casillas no vacías (4 a 29). Una búsqueda sin éxito solo puede terminar en una `VACIA`, y la primera después de la 10 es la 30: de la 10 a la 30 son 21 casillas. La lápida de la 10 no ayuda, porque desde ahí no se puede saber si la matrícula se movió más adelante.

Con cientos de bajas y altas, las lápidas se acumulan y no se quitan. Las casillas `VACIA` dejan de existir aunque n sea pequeño: la tabla puede tener α real bajo y aun así estar "llena" de lápidas. Las búsquedas sin éxito y las inserciones (que también tienen que llegar a una `VACIA`) terminarían recorriendo la tabla completa: O(m) en lugar de O(1). La solución es hacer rehash periódicamente, contando las lápidas como ocupación, porque el rehash no las copia. Es lo que se ve en el paso 6.

**3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?**

A00846007 tiene h = 17. Después de las bajas, la casilla 17 era `BORRADA` y A00846007 seguía en la 18. Insertar habría visto la lápida en el primer sondeo y la habría puesto en la 17. Habría quedado **duplicada** (en 17 y en 18) en lugar de rechazarse. El problema crece después: si luego se da de baja, `eliminar` encuentra y borra solo la copia de la 17, y la de la 18 sigue apareciendo en las búsquedas como si el alumno siguiera inscrito. Por eso insertar debe seguir hasta una `VACIA` (2 sondeos en este caso) antes de usar la lápida.

**4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?**

Se degrada más el **sondeo lineal**. En encadenamiento el costo esperado de una búsqueda exitosa es ≈ 1 + α/2 ≈ 1.45, porque cada lista solo crece con sus propias colisiones. En sondeo lineal es ≈ ½·(1 + 1/(1−α)) ≈ 5.5 para búsquedas exitosas y ≈ ½·(1 + 1/(1−α)²) ≈ 50 para búsquedas sin éxito. Esto se debe al agrupamiento primario: los bloques crecen, y cuanto más grande es un bloque, más probable es que una nueva llave caiga en él y lo alargue más. Los datos lo confirman: 1.54 contra 2.82 en promedio, un bloque de 26 de 31 casillas, y 21 sondeos para buscar a un alumno que no está (contra 0 comparaciones en encadenamiento).

Con m = 67 (α ≈ 0.42) las dos tablas quedan prácticamente iguales: 1.11 contra 1.18, un bloque más largo de solo 4, y 3 colisiones en cada una. Sondeo lineal funciona bien con α bajo (suele recomendarse mantenerlo debajo de ~0.5–0.7). Encadenamiento tolera α altos, incluso mayores que 1.

**5. ¿Qué hace buena o mala a una función hash para matrículas?**

**Buena:** que use toda la llave y reparta de forma uniforme *las llaves reales*, sin importar el m. **Mala:** que dependa de una parte de la llave o que interactúe con m. Con los datos de la tabla:

- **Ignorar parte de la llave es lo peor.** La polinomial base 31 con m = 31 solo usaba el último dígito: 10 casillas posibles, 21 vacías, una lista de 7 y 10.68 sondeos en promedio. Pasa lo mismo con cualquier función cuyo multiplicador o base comparta factores con m. Por eso se recomienda m primo y que no divida a la base.
- **El orden de las matrículas importa.** Son números casi consecutivos que comparten prefijos (A0084…). `número mod m` con m primo aprovecha justo eso: con m = 67 dejó solo 42 vacías, mejor que lo esperado al azar (≈ 44).
- **La robustez también importa.** Con m = 31, `mod m` dejó 14 vacías y una lista de 4, y la mía (con mezcla de bits) dejó 10 vacías y listas de máximo 2. Una buena función de mezcla no depende de la estructura de las llaves ni de m. Puede perder un poco cuando los datos tienen un patrón que `mod` aprovecha, pero nunca falla de forma catastrófica.
- **Debe ser rápida y determinista.** Las tres son O(longitud de la matrícula).
