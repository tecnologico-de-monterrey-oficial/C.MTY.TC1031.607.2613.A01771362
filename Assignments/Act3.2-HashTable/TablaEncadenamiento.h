// Pamela Hernández
// A01771362
// TablaEncadenamiento.h
// Tabla hash con encadenamiento (separate chaining / hashing abierto):
// cada casilla guarda una lista ligada con las matrículas que caen ahí.
#ifndef TABLA_ENCADENAMIENTO_H
#define TABLA_ENCADENAMIENTO_H

#include <algorithm>
#include <iomanip>
#include <list>
#include <ostream>
#include <string>
#include <vector>

#include "Hash.h"

struct ResultadoEncadenamiento {
    bool exito;           // insertar: se insertó / buscar: se encontró / eliminar: se borró
    int casilla;          // casilla (lista) donde está o quedó la matrícula
    int comparaciones;    // matrículas de la lista comparadas con la buscada
};

struct EstadisticasEncadenamiento {
    int n, m;
    double alfa;
    int vacias;
    int colisiones;       // matrículas que llegaron a una lista que ya tenía algo = n - casillas no vacías
    int listaMasLarga;
    double promedioExitosa;
};

class TablaEncadenamiento {
public:
    TablaEncadenamiento(int m, FuncionHash h) : tabla(m), m(m), n(0), hash(h) {}

    int tamano() const { return m; }
    int elementos() const { return n; }

    int casillaDe(const std::string& matricula) const { return hash(matricula, m); }

    // Busca en la lista de su casilla. Cada matrícula comparada cuenta 1; lista vacía cuesta 0.
    ResultadoEncadenamiento buscar(const std::string& matricula) const {
        int i = casillaDe(matricula);
        int comparaciones = 0;
        for (const std::string& actual : tabla[i]) {
            ++comparaciones;
            if (actual == matricula) return {true, i, comparaciones};
        }
        return {false, i, comparaciones};
    }

    // Rechaza repetidas: primero recorre la lista y, si no está, la agrega al final.
    ResultadoEncadenamiento insertar(const std::string& matricula) {
        ResultadoEncadenamiento r = buscar(matricula);
        if (r.exito) return {false, r.casilla, r.comparaciones};
        tabla[r.casilla].push_back(matricula);
        ++n;
        return {true, r.casilla, r.comparaciones};
    }

    // Baja: quita el nodo de su lista.
    ResultadoEncadenamiento eliminar(const std::string& matricula) {
        int i = casillaDe(matricula);
        int comparaciones = 0;
        for (auto it = tabla[i].begin(); it != tabla[i].end(); ++it) {
            ++comparaciones;
            if (*it == matricula) {
                tabla[i].erase(it);
                --n;
                return {true, i, comparaciones};
            }
        }
        return {false, i, comparaciones};
    }

    // Crea una tabla de tamaño nuevoM y reinserta recorriendo de la casilla 0 a la m-1,
    // cada lista de principio a fin.
    void rehash(int nuevoM) {
        std::vector<std::list<std::string>> vieja = std::move(tabla);
        tabla.assign(nuevoM, {});
        m = nuevoM;
        n = 0;
        for (const auto& lista : vieja)
            for (const std::string& matricula : lista) insertar(matricula);
    }

    void imprimir(std::ostream& out) const {
        for (int i = 0; i < m; ++i) {
            out << "[" << i << "] ";
            if (tabla[i].empty()) {
                out << "-";
            } else {
                bool primero = true;
                for (const std::string& matricula : tabla[i]) {
                    if (!primero) out << " -> ";
                    out << matricula;
                    primero = false;
                }
            }
            out << "\n";
        }
    }

    EstadisticasEncadenamiento estadisticas() const {
        EstadisticasEncadenamiento e{};
        e.n = n;
        e.m = m;
        e.alfa = static_cast<double>(n) / m;
        int noVacias = 0;
        long long sumaComparaciones = 0;
        for (const auto& lista : tabla) {
            int largo = static_cast<int>(lista.size());
            if (largo == 0) ++e.vacias; else ++noVacias;
            e.listaMasLarga = std::max(e.listaMasLarga, largo);
            // El k-ésimo elemento de la lista cuesta k comparaciones: 1 + 2 + ... + largo.
            sumaComparaciones += static_cast<long long>(largo) * (largo + 1) / 2;
        }
        e.colisiones = n - noVacias;
        e.promedioExitosa = n > 0 ? static_cast<double>(sumaComparaciones) / n : 0.0;
        return e;
    }

    void imprimirEstadisticas(std::ostream& out) const {
        EstadisticasEncadenamiento e = estadisticas();
        out << std::fixed << std::setprecision(2);
        out << "n = " << e.n << ", m = " << e.m << ", alfa = n/m = " << e.alfa << "\n";
        out << "Casillas vacias: " << e.vacias << "\n";
        out << "Colisiones: " << e.colisiones << "\n";
        out << "Lista mas larga: " << e.listaMasLarga << "\n";
        out << "Promedio de comparaciones (busqueda exitosa): " << e.promedioExitosa << "\n";
        out.unsetf(std::ios::fixed);
    }

private:
    std::vector<std::list<std::string>> tabla;
    int m;
    int n;
    FuncionHash hash;
};

#endif
