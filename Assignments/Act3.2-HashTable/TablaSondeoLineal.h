// Pamela Hernández Camacho
//TablaSondeoLineal.h
// Tabla hash con direccionamiento abierto y sondeo lineal: si la casilla h está ocupada,
// se prueba h+1, h+2, ... (mod m). Las bajas dejan una lápida (BORRADA).
#ifndef TABLA_SONDEO_LINEAL_H
#define TABLA_SONDEO_LINEAL_H

#include <algorithm>
#include <iomanip>
#include <ostream>
#include <string>
#include <vector>

#include "Hash.h"

enum class Estado { VACIA, OCUPADA, BORRADA };

struct Casilla {
    std::string matricula;
    Estado estado = Estado::VACIA;
};

struct ResultadoSondeo {
    bool exito;     // insertar: se insertó / buscar: se encontró / eliminar: se borró
    int casilla;    // casilla donde está o quedó (-1 si no aplica)
    int sondeos;    // casillas revisadas, incluida la VACIA donde termina una búsqueda sin éxito
};

struct EstadisticasSondeo {
    int n, m;
    double alfa;
    int vacias;
    int colisiones;     // matrículas que no quedaron en su casilla h (tuvieron que recorrerse)
    int bloqueMasLargo; // casillas consecutivas OCUPADA/BORRADA (circular)
    int borradas;
    double promedioExitosa;
};

class TablaSondeoLineal {
public:
    TablaSondeoLineal(int m, FuncionHash h, bool sinLapidas = false)
        : tabla(m), m(m), n(0), hash(h), sinLapidas(sinLapidas) {}

    int tamano() const { return m; }
    int elementos() const { return n; }
    bool modoSinLapidas() const { return sinLapidas; }

    int casillaDe(const std::string& matricula) const { return hash(matricula, m); }

    // Recorre desde h. No se detiene en BORRADA, solo en VACIA (o al dar la vuelta completa).
    ResultadoSondeo buscar(const std::string& matricula) const {
        int i = casillaDe(matricula);
        for (int sondeos = 1; sondeos <= m; ++sondeos) {
            const Casilla& c = tabla[i];
            if (c.estado == Estado::VACIA) return {false, -1, sondeos};
            if (c.estado == Estado::OCUPADA && c.matricula == matricula) return {true, i, sondeos};
            i = (i + 1) % m;
        }
        return {false, -1, m};
    }

    // Reutiliza la primera BORRADA que encuentre, pero sigue sondeando hasta una VACIA para
    // confirmar que la matrícula no esté ya más adelante. Si está, la rechaza.
    ResultadoSondeo insertar(const std::string& matricula) {
        int i = casillaDe(matricula);
        int primeraBorrada = -1;
        int sondeos = 0;
        int destino = -1;
        while (sondeos < m) {
            ++sondeos;
            Casilla& c = tabla[i];
            if (c.estado == Estado::VACIA) { destino = i; break; }
            if (c.estado == Estado::OCUPADA && c.matricula == matricula) return {false, i, sondeos};
            if (c.estado == Estado::BORRADA && primeraBorrada == -1) primeraBorrada = i;
            i = (i + 1) % m;
        }
        if (primeraBorrada != -1) destino = primeraBorrada;
        if (destino == -1) return {false, -1, sondeos};   // tabla llena
        tabla[destino].matricula = matricula;
        tabla[destino].estado = Estado::OCUPADA;
        ++n;
        return {true, destino, sondeos};
    }

    // Baja: marca la casilla como BORRADA (lápida). En modo sin lápidas la deja VACIA.
    ResultadoSondeo eliminar(const std::string& matricula) {
        ResultadoSondeo r = buscar(matricula);
        if (!r.exito) return r;
        Casilla& c = tabla[r.casilla];
        if (sinLapidas) {
            c.matricula.clear();
            c.estado = Estado::VACIA;
        } else {
            c.estado = Estado::BORRADA;   // se conserva la matrícula solo como dato; ya no cuenta
        }
        --n;
        return r;
    }

    // Nueva tabla de tamaño nuevoM; reinserta las OCUPADA recorriendo de la casilla 0 a la m-1.
    // Las lápidas no se copian.
    void rehash(int nuevoM) {
        std::vector<Casilla> vieja = std::move(tabla);
        tabla.assign(nuevoM, Casilla{});
        m = nuevoM;
        n = 0;
        for (const Casilla& c : vieja)
            if (c.estado == Estado::OCUPADA) insertar(c.matricula);
    }

    void imprimir(std::ostream& out) const {
        for (int i = 0; i < m; ++i) {
            const Casilla& c = tabla[i];
            out << "[" << i << "] ";
            if (c.estado == Estado::VACIA) out << "VACIA";
            else if (c.estado == Estado::BORRADA) out << "BORRADA";
            else out << c.matricula << " (h=" << casillaDe(c.matricula) << ")";
            out << "\n";
        }
    }

    EstadisticasSondeo estadisticas() const {
        EstadisticasSondeo e{};
        e.n = n;
        e.m = m;
        e.alfa = static_cast<double>(n) / m;
        long long sumaSondeos = 0;
        for (int i = 0; i < m; ++i) {
            const Casilla& c = tabla[i];
            if (c.estado == Estado::VACIA) ++e.vacias;
            if (c.estado == Estado::BORRADA) ++e.borradas;
            if (c.estado == Estado::OCUPADA) {
                if (casillaDe(c.matricula) != i) ++e.colisiones;
                sumaSondeos += buscar(c.matricula).sondeos;
            }
        }
        // Bloque más largo de casillas no vacías, considerando que la tabla es circular.
        if (e.vacias == 0) {
            e.bloqueMasLargo = m;
        } else {
            for (int inicio = 0; inicio < m; ++inicio) {
                int anterior = (inicio - 1 + m) % m;
                if (tabla[inicio].estado == Estado::VACIA || tabla[anterior].estado != Estado::VACIA)
                    continue;   // solo medir desde el principio de cada bloque
                int largo = 0;
                while (tabla[(inicio + largo) % m].estado != Estado::VACIA) ++largo;
                e.bloqueMasLargo = std::max(e.bloqueMasLargo, largo);
            }
        }
        e.promedioExitosa = n > 0 ? static_cast<double>(sumaSondeos) / n : 0.0;
        return e;
    }

    void imprimirEstadisticas(std::ostream& out) const {
        EstadisticasSondeo e = estadisticas();
        out << std::fixed << std::setprecision(2);
        out << "n = " << e.n << ", m = " << e.m << ", alfa = n/m = " << e.alfa << "\n";
        out << "Casillas vacias: " << e.vacias << "\n";
        out << "Colisiones (matriculas fuera de su casilla h): " << e.colisiones << "\n";
        out << "Bloque mas largo de casillas ocupadas/borradas: " << e.bloqueMasLargo << "\n";
        out << "Casillas BORRADAS: " << e.borradas << "\n";
        out << "Promedio de sondeos (busqueda exitosa): " << e.promedioExitosa << "\n";
        out.unsetf(std::ios::fixed);
    }

private:
    std::vector<Casilla> tabla;
    int m;
    int n;
    FuncionHash hash;
    bool sinLapidas;
};

#endif
