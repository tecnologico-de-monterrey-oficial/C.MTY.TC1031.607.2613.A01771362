// Pamela Hernández Camacho
// A01771362
/*
 * MinHeap.h
 * Monticulo minimo (min-heap) generico sobre un vector. El elemento T debe
 * definir operator<. Se usa como cola de prioridad en Dijkstra.
 */
#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class MinHeap {
 public:
  bool empty() const { return data_.empty(); }
  std::size_t size() const { return data_.size(); }

  // Agrega un elemento. O(log n).
  void push(const T& item) {
    data_.push_back(item);
    siftUp(data_.size() - 1);
  }

  // Consulta el minimo sin sacarlo. O(1).
  const T& top() const {
    if (data_.empty()) {
      throw std::out_of_range("MinHeap::top en un heap vacio");
    }
    return data_[0];
  }

  // Saca y regresa el minimo. O(log n).
  T pop() {
    if (data_.empty()) {
      throw std::out_of_range("MinHeap::pop en un heap vacio");
    }
    T minimum = data_[0];
    data_[0] = data_.back();
    data_.pop_back();
    if (!data_.empty()) {
      siftDown(0);
    }
    return minimum;
  }

 private:
  void siftUp(std::size_t index) {
    while (index > 0) {
      std::size_t parent = (index - 1) / 2;
      if (!(data_[index] < data_[parent])) {
        break;
      }
      swapItems(index, parent);
      index = parent;
    }
  }

  void siftDown(std::size_t index) {
    std::size_t n = data_.size();
    while (true) {
      std::size_t left = 2 * index + 1;
      std::size_t right = left + 1;
      std::size_t smallest = index;
      if (left < n && data_[left] < data_[smallest]) smallest = left;
      if (right < n && data_[right] < data_[smallest]) smallest = right;
      if (smallest == index) {
        break;
      }
      swapItems(index, smallest);
      index = smallest;
    }
  }

  void swapItems(std::size_t a, std::size_t b) {
    T tmp = data_[a];
    data_[a] = data_[b];
    data_[b] = tmp;
  }

  std::vector<T> data_;
};

#endif  // MIN_HEAP_H