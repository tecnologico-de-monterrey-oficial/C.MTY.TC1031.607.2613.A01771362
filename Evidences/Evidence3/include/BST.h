#ifndef BST_H
#define BST_H

/*
 * BST.h
 * Arbol Binario de Busqueda con contador de apariciones por nodo.
 * Insertar una llave repetida incrementa el contador en vez de crear un nodo.
 * La llave solo necesita los operadores < y == (para IPs se usa uint32_t,
 * asi la comparacion es numerica y no de texto).
 *
 * Comparaciones: se cuenta UNA comparacion por nodo visitado (comparacion de
 * tres vias: menor, igual o mayor).
 */

#include <cstddef>

template <typename Key>
class BST {
private:
    struct Node {
        Key key;
        std::size_t count;
        Node* left;
        Node* right;
        explicit Node(const Key& k) : key(k), count(1), left(nullptr), right(nullptr) {}
    };

    Node* root_ = nullptr;
    std::size_t nodes_ = 0;       // llaves distintas
    std::size_t total_ = 0;       // suma de contadores

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    static int heightOf(const Node* n) {
        if (!n) return 0;
        int hl = heightOf(n->left);
        int hr = heightOf(n->right);
        return 1 + (hl > hr ? hl : hr);
    }

    template <typename Visit>
    static void inorderFrom(const Node* n, Visit& visit) {
        if (!n) return;
        inorderFrom(n->left, visit);
        visit(n->key, n->count);
        inorderFrom(n->right, visit);
    }

public:
    BST() = default;
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    ~BST() { destroy(root_); }

    // Iterativo: no se desborda la pila aunque el arbol degenere en lista.
    // O(h): O(log n) promedio, O(n) peor caso (llaves insertadas en orden).
    void insert(const Key& key) {
        ++total_;
        if (!root_) { root_ = new Node(key); ++nodes_; return; }
        Node* cur = root_;
        while (true) {
            if (key == cur->key) { ++cur->count; return; }
            Node*& next = (key < cur->key) ? cur->left : cur->right;
            if (!next) { next = new Node(key); ++nodes_; return; }
            cur = next;
        }
    }

    // Regresa cuantas veces aparece la llave (0 si no existe) y en 'comparisons'
    // cuantos nodos se compararon. Solo baja por UNA rama: O(h).
    std::size_t search(const Key& key, std::size_t& comparisons) const {
        comparisons = 0;
        const Node* cur = root_;
        while (cur) {
            ++comparisons;
            if (key == cur->key) return cur->count;
            cur = (key < cur->key) ? cur->left : cur->right;
        }
        return 0;
    }

    std::size_t size() const { return nodes_; }          // nodos (llaves distintas)
    std::size_t totalCount() const { return total_; }    // inserciones totales
    bool empty() const { return nodes_ == 0; }

    // Altura en niveles: 0 vacio, 1 con solo la raiz. O(n)
    int height() const { return heightOf(root_); }

    // Recorrido inorden (llaves en orden ascendente). visit(llave, contador). O(n)
    template <typename Visit>
    void inorder(Visit visit) const { inorderFrom(root_, visit); }
};

#endif