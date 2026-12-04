// pamela Hernández
//a01771362
//Hash.h
// Funciones hash para matrículas con formato A00000000.
#ifndef HASH_H
#define HASH_H

#include <cstdint>
#include <functional>
#include <string>

// Una función hash recibe la matrícula y el tamaño de la tabla y regresa una casilla en [0, m).
using FuncionHash = std::function<int(const std::string&, int)>;

// Número de la matrícula sin la letra A: "A01287044" -> 1287044.
inline long long numeroMatricula(const std::string& matricula) {
    long long numero = 0;
    for (size_t i = 1; i < matricula.size(); ++i) {
        numero = numero * 10 + (matricula[i] - '0');
    }
    return numero;
}

// h(k) = número mod m. Ejemplo: A01287044 -> 1287044 mod 31 = 17.
inline int hashModulo(const std::string& matricula, int m) {
    return static_cast<int>(numeroMatricula(matricula) % m);
}

// Polinomial base 31 sobre los caracteres, incluida la 'A' (método de Horner):
// h = (((c0 * 31 + c1) * 31 + c2) * 31 + ...) mod m
inline int hashPolinomial31(const std::string& matricula, int m) {
    long long h = 0;
    for (char c : matricula) {
        h = (h * 31 + static_cast<unsigned char>(c)) % m;
    }
    return static_cast<int>(h);
}

// Función propia: mezcla los bits del número con el finalizador de MurmurHash3 (fmix64)
// y después aplica mod m. Cada bit de entrada afecta a todos los bits de salida, así que
// matrículas casi iguales (A00843802, A00843809) terminan en casillas sin relación entre sí,
// y el resultado ya no depende de que m sea primo ni de que m no divida a la base.
inline int hashPropio(const std::string& matricula, int m) {
    uint64_t k = static_cast<uint64_t>(numeroMatricula(matricula));
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return static_cast<int>(k % static_cast<uint64_t>(m));
}

#endif