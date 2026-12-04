//Pamela Hernández Camacho
//A01771362
#ifndef MinHeap_h
#define MinHeap_h

#include <iostream>
#include <vector>
#include <stdexcept>

// Min Heap: el dato con mayor prioridad es el más pequeño
template <typename T>
class MinHeap {
private:
    std::vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);
public:
    MinHeap() {};
    MinHeap(std::vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

// shiftdown: baja el dato mientras algún hijo sea menor
template <typename T>
void MinHeap<T>::shiftDown(int aux) {
    // obtenemos el ultimo parent
    int lastParent = (int)heap.size() / 2 - 1;
    // iteramos mientras aux sea padre
    while (aux <= lastParent) {
        // calculamos el índice del primer hijo
        int first = aux * 2 + 1;
        // variable para determinar cual hijo es menor
        int younger;
        if (first == (int)heap.size() - 1) {
            // tiene un hijo
            younger = first;
        } else {
            // tiene dos hijos
            int second = aux * 2 + 2;
            // validamos cual tiene mayor prioridad (el menor)
            younger = (heap[first] < heap[second]) ? first : second;
        }
        // comparamos si el menor de los hijos es menor a aux
        if (heap[younger] < heap[aux]) {
            swap(aux, younger);
            aux = younger;
        } else {
            aux = lastParent + 1;
        }
    }
}

// constructor en base a una lista
template <typename T>
MinHeap<T>::MinHeap(std::vector<T> list) {
    heap = list;
    // iteramos desde el último de los padres hasta el primero
    int parent = (int)heap.size() / 2 - 1;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// pop: saca el dato con mayor prioridad (el menor)
// Precondición: el heap tiene al menos 1 dato
template <typename T>
T MinHeap<T>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        shiftDown(0);
        return data;
    }
    throw std::out_of_range("MinHeap is empty");
}

// push: agrega un dato al heap
template <typename T>
void MinHeap<T>::push(T data) {
    // agrego el elemento al final de la lista
    heap.push_back(data);
    int index = (int)heap.size() - 1;
    // subo el dato mientras sea menor que su padre
    while (index > 0) {
        int father = (index - 1) / 2;
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
        } else {
            return;
        }
    }
}

// top: regresa el dato con mayor prioridad sin sacarlo
// Precondición: el heap tiene al menos 1 dato
template <typename T>
T MinHeap<T>::top() {
    if (heap.size() > 0) {
        return heap[0];
    }
    throw std::out_of_range("MinHeap is empty");
}

// empty: regresa true si el heap no tiene datos
template <typename T>
bool MinHeap<T>::empty() {
    return heap.size() == 0;
}

// size: regresa la cantidad de datos del heap
template <typename T>
int MinHeap<T>::size() {
    return (int)heap.size();
}

template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < (int)heap.size(); i++) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) {
    if (index >= (int)heap.size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    std::cout << std::endl;
    for (int i = 5; i < space; i++) {
        std::cout << " ";
    }
    std::cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif /* MinHeap_h */