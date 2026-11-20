#ifndef HEAP_H //evitamos que el archivo se incluya dos veces y el compilador diga de que ay ya existe
#define HEAP_H
#include <vector>
#include <stdexcept> // es una biblioteca estándar de excepciones, me deja lanzar y capturar errores predefinidos durante la ejecución del programa.

template <typename T> //la clase sirve para cualquier tipo
class Heap {
private:
    std::vector<T> data_; //es un vector que es el arbol,

public:
    void push(const T& value) { //lo ponemos al final
        data_.push_back(value);
    }

    const T& top() const { //la raíz simepre esta en data[0] si está vacío solo lanzamos un error en lugar de leer mugrero
        if (data_.empty()) throw std::underflow_error("top() en heap vacio");
        return data_[0];
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }
};

#endif