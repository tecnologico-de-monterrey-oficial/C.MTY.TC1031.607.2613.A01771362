#ifndef HEAP_H
#define HEAP_H

/*
 * Heap.h
 * Heap binario generico sobre un arreglo (std::vector solo como almacenamiento).
 * El comparador decide la prioridad: cmp(a, b) == true significa que 'a'
 * debe quedar MAS ARRIBA que 'b'. Con MayorPrimero la clase es un MaxHeap y
 * con MenorPrimero es un MinHeap; la logica de subir/bajar es la misma.
 *
 * Indices (raiz en 0): padre(i) = (i - 1) / 2, hijoIzq(i) = 2i + 1, hijoDer(i) = 2i + 2.
 */

#include <cstddef>
#include <stdexcept>
#include <vector>

// Comparador para MaxHeap: el mayor queda arriba.
struct MayorPrimero {
    template <typename T>
    bool operator()(const T& a, const T& b) const { return b < a; }
};

// Comparador para MinHeap: el menor queda arriba.
struct MenorPrimero {
    template <typename T>
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T, typename Compare>
class Heap {
private:
    std::vector<T> data_;
    Compare cmp_;
    unsigned long long comparisons_ = 0;

    // Toda comparacion pasa por aqui para poder contarla.
    bool higher(const T& a, const T& b) {
        ++comparisons_;
        return cmp_(a, b);
    }

    void swapAt(std::size_t i, std::size_t j) {
        T tmp = data_[i];
        data_[i] = data_[j];
        data_[j] = tmp;
    }

    // Sift-up: el elemento en 'i' sube mientras tenga mas prioridad que su padre.
    // O(log n) comparaciones (a lo mas la altura del arbol).
    void siftUp(std::size_t i) {
        while (i > 0) {
            std::size_t parent = (i - 1) / 2;
            if (!higher(data_[i], data_[parent])) break;
            swapAt(i, parent);
            i = parent;
        }
    }

    // Sift-down: el elemento en 'i' baja intercambiandose con el hijo de MAYOR
    // prioridad, mientras ese hijo tenga mas prioridad que el.
    // O(log n): hasta 2 comparaciones por nivel.
    void siftDown(std::size_t i) {
        std::size_t n = data_.size();
        while (true) {
            std::size_t left = 2 * i + 1;
            if (left >= n) break;                 // 'i' es hoja
            std::size_t best = left;
            std::size_t right = left + 1;
            if (right < n && higher(data_[right], data_[left])) best = right;
            if (!higher(data_[best], data_[i])) break;  // ya cumple la propiedad
            swapAt(i, best);
            i = best;
        }
    }

public:
    explicit Heap(Compare cmp = Compare()) : cmp_(cmp) {}

    // O(log n)
    void push(const T& value) {
        data_.push_back(value);
        siftUp(data_.size() - 1);
    }

    // O(1). Lanza std::underflow_error si esta vacio.
    const T& top() const {
        if (data_.empty()) throw std::underflow_error("top() en heap vacio");
        return data_[0];
    }

    // O(log n). Lanza std::underflow_error si esta vacio.
    void pop() {
        if (data_.empty()) throw std::underflow_error("pop() en heap vacio");
        data_[0] = data_.back();
        data_.pop_back();
        if (!data_.empty()) siftDown(0);
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    // Altura en niveles: 0 si esta vacio, 1 con un solo nodo, floor(log2 n) + 1 en general.
    // Un heap siempre es un arbol completo, por eso la altura solo depende de n. O(log n)
    int height() const {
        int h = 0;
        for (std::size_t n = data_.size(); n > 0; n /= 2) ++h;
        return h;
    }

    unsigned long long comparisons() const { return comparisons_; }
    void resetComparisons() { comparisons_ = 0; }

    // Verifica la propiedad de heap (solo para pruebas). No cuenta comparaciones.
    bool isValid() const {
        for (std::size_t i = 1; i < data_.size(); ++i)
            if (cmp_(data_[i], data_[(i - 1) / 2])) return false;
        return true;
    }
};

template <typename T>
using MaxHeap = Heap<T, MayorPrimero>;

template <typename T>
using MinHeap = Heap<T, MenorPrimero>;

#endif
