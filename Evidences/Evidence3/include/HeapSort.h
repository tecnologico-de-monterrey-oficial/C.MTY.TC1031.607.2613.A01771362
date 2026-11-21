#ifndef HEAP_SORT_H
#define HEAP_SORT_H

/*
 * HeapSort.h
 * Heap Sort usando la clase Heap propia: se insertan todos los elementos y
 * despues se extraen uno por uno. El orden de salida lo define el comparador:
 *   - MayorPrimero (MaxHeap) -> de mayor a menor
 *   - MenorPrimero (MinHeap) -> de menor a mayor
 *
 * Complejidad: O(n log n) en mejor, promedio y peor caso.
 * Memoria adicional: O(n) (el heap y el vector de salida).
 * No es estable: elementos "iguales" pueden salir en otro orden.
 */

#include <cstddef>
#include <vector>
#include "Heap.h"

struct HeapSortStats {
    unsigned long long comparisons = 0;  // comparaciones de push + pop
    int heightFull = 0;                  // altura del heap con todos los elementos
};

template <typename T, typename Compare>
std::vector<T> heapSort(const std::vector<T>& input, Compare cmp, HeapSortStats& stats) {
    Heap<T, Compare> heap(cmp);
    for (std::size_t i = 0; i < input.size(); ++i) heap.push(input[i]);
    stats.heightFull = heap.height();

    std::vector<T> result;
    result.reserve(input.size());
    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }
    stats.comparisons = heap.comparisons();
    return result;
}

#endif