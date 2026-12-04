// Pamela Hernández Camacho
// A01771362
/*
 * MergeSort.h
 * Merge Sort generico y estable con contador de comparaciones.
 * less(a, b) debe regresar true si a va antes que b.
 * Complejidad: O(n log n) en mejor, promedio y peor caso; O(n) de memoria.
 */
#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <cstddef>
#include <vector>

namespace sorting {

template <typename T, typename Less>
void merge(std::vector<T>& data, std::vector<T>& buffer, std::size_t low,
           std::size_t mid, std::size_t high, Less& less,
           long long& comparisons) {
  std::size_t i = low;
  std::size_t j = mid + 1;
  std::size_t k = low;
  while (i <= mid && j <= high) {
    ++comparisons;
    // Si data[j] no es estrictamente menor se toma data[i]: asi es estable.
    if (less(data[j], data[i])) {
      buffer[k++] = data[j++];
    } else {
      buffer[k++] = data[i++];
    }
  }
  while (i <= mid) buffer[k++] = data[i++];
  while (j <= high) buffer[k++] = data[j++];
  for (std::size_t p = low; p <= high; ++p) {
    data[p] = buffer[p];
  }
}

template <typename T, typename Less>
void mergeSortRange(std::vector<T>& data, std::vector<T>& buffer,
                    std::size_t low, std::size_t high, Less& less,
                    long long& comparisons) {
  if (low >= high) {
    return;
  }
  std::size_t mid = low + (high - low) / 2;
  mergeSortRange(data, buffer, low, mid, less, comparisons);
  mergeSortRange(data, buffer, mid + 1, high, less, comparisons);
  merge(data, buffer, low, mid, high, less, comparisons);
}

// Ordena data y regresa el numero de comparaciones realizadas.
template <typename T, typename Less>
long long mergeSort(std::vector<T>& data, Less less) {
  long long comparisons = 0;
  if (data.size() > 1) {
    std::vector<T> buffer(data.size());
    mergeSortRange(data, buffer, 0, data.size() - 1, less, comparisons);
  }
  return comparisons;
}

}  // namespace sorting

#endif  // MERGE_SORT_H
