// Pamela Hernández Camacho
// A01771362
/*
 * HashExperiment.h
 * Experimento B.3: construye la tabla de ciudades con dos funciones hash
 * distintas (mismo rehash) y compara sus estadisticas. Tambien contiene la
 * impresion de estadisticas que usan el menu y tests.cpp.
 */
#ifndef HASH_EXPERIMENT_H
#define HASH_EXPERIMENT_H

#include <ostream>
#include <string>
#include <vector>

#include "HashTable.h"

struct ExperimentResult {
  HashStats stats;
  double averageComparisons;  // busqueda exitosa promedio
};

// Inserta las claves (en el orden dado) en una tabla con la funcion hash
// indicada y mide las comparaciones promedio de una busqueda exitosa.
ExperimentResult runHashExperiment(const std::vector<std::string>& keys,
                                   HashKind kind);

// Imprime m, n, alfa, casillas vacias, lista mas larga y rehashes.
void printHashStats(std::ostream& out, const HashStats& stats);

// Imprime la tabla comparativa de las dos funciones hash.
void printExperimentTable(std::ostream& out, const ExperimentResult& poly,
                          const ExperimentResult& first);

#endif  // HASH_EXPERIMENT_H