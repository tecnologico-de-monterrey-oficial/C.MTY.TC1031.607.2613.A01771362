// Pamela Hernández Camacho
// A01771362
#include <iostream>
#include <vector>
#include <limits>
using namespace std;
#include "Heap.h"
#include "MinHeap.h"

// lee un entero validando que el usuario no escriba texto
int leerEntero(string mensaje) {
    int n;
    cout << mensaje;
    while (!(cin >> n)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada inválida, escribe un número entero: ";
    }
    return n;
}

// pregunta en cuál heap se hará la operación (1 = MaxHeap, 2 = MinHeap)
int elegirHeap() {
    int op = leerEntero("¿En cuál heap? (1 = MaxHeap, 2 = MinHeap): ");
    while (op != 1 && op != 2) {
        op = leerEntero("Opción inválida. Escribe 1 o 2: ");
    }
    return op;
}

// heapSort ascendente: un MinHeap siempre saca primero el menor
vector<int> heapSortAscendente(vector<int> lista) {
    MinHeap<int> h(lista);   // construye el heap en O(n)
    vector<int> ordenada;
    while (!h.empty()) {
        ordenada.push_back(h.pop());   // cada pop es O(log n)
    }
    return ordenada;
}

// heapSort descendente: un MaxHeap siempre saca primero el mayor
vector<int> heapSortDescendente(vector<int> lista) {
    Heap<int> h(lista);
    vector<int> ordenada;
    while (!h.empty()) {
        ordenada.push_back(h.pop());
    }
    return ordenada;
}

void imprimirLista(vector<int> lista) {
    for (int i = 0; i < (int)lista.size(); i++) {
        cout << lista[i] << " ";
    }
    cout << endl;
}

void mostrarMenu() {
    cout << "\n========== MENÚ HEAP ==========\n";
    cout << "1. Insertar valor (push)\n";
    cout << "2. Eliminar el tope (pop)\n";
    cout << "3. Consultar el tope (top)\n";
    cout << "4. Verificar si está vacío (empty)\n";
    cout << "5. Obtener el tamaño (size)\n";
    cout << "6. Mostrar los heaps\n";
    cout << "7. heapSort (ascendente y descendente)\n";
    cout << "0. Salir\n";
    cout << "===============================\n";
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion;

    do {
        mostrarMenu();
        opcion = leerEntero("Elige una opción: ");

        switch (opcion) {
        case 1: {
            int cual = elegirHeap();
            int valor = leerEntero("Valor a insertar: ");
            if (cual == 1) maxHeap.push(valor);
            else minHeap.push(valor);
            cout << "Se insertó " << valor << ".\n";
            break;
        }
        case 2: {
            int cual = elegirHeap();
            // validamos la precondición antes de llamar a pop
            if (cual == 1) {
                if (maxHeap.empty()) cout << "El MaxHeap está vacío, no hay tope que eliminar.\n";
                else cout << "Se eliminó el tope: " << maxHeap.pop() << "\n";
            } else {
                if (minHeap.empty()) cout << "El MinHeap está vacío, no hay tope que eliminar.\n";
                else cout << "Se eliminó el tope: " << minHeap.pop() << "\n";
            }
            break;
        }
        case 3: {
            int cual = elegirHeap();
            if (cual == 1) {
                if (maxHeap.empty()) cout << "El MaxHeap está vacío.\n";
                else cout << "Tope del MaxHeap: " << maxHeap.top() << "\n";
            } else {
                if (minHeap.empty()) cout << "El MinHeap está vacío.\n";
                else cout << "Tope del MinHeap: " << minHeap.top() << "\n";
            }
            break;
        }
        case 4: {
            int cual = elegirHeap();
            bool vacio = (cual == 1) ? maxHeap.empty() : minHeap.empty();
            cout << (vacio ? "Sí, está vacío.\n" : "No, tiene datos.\n");
            break;
        }
        case 5: {
            int cual = elegirHeap();
            int tam = (cual == 1) ? maxHeap.size() : minHeap.size();
            cout << "Tamaño: " << tam << "\n";
            break;
        }
        case 6: {
            cout << "MaxHeap: ";
            maxHeap.print();
            maxHeap.printTree(0, 0);
            cout << "\nMinHeap: ";
            minHeap.print();
            minHeap.printTree(0, 0);
            break;
        }
        case 7: {
            vector<int> lista;
            int usarEjemplo = leerEntero("1 = usar lista de ejemplo, 2 = escribir mi lista: ");
            if (usarEjemplo == 2) {
                int n = leerEntero("¿Cuántos números? ");
                for (int i = 0; i < n; i++) {
                    lista.push_back(leerEntero("Número " + to_string(i + 1) + ": "));
                }
            } else {
                lista = {30, 50, 20, 90, 40, 80, 70};
            }
            cout << "Lista original:     ";
            imprimirLista(lista);
            cout << "Orden ascendente:   ";
            imprimirLista(heapSortAscendente(lista));
            cout << "Orden descendente:  ";
            imprimirLista(heapSortDescendente(lista));
            break;
        }
        case 0:
            cout << "¡Hasta luego!\n";
            break;
        default:
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);

    return 0;
}