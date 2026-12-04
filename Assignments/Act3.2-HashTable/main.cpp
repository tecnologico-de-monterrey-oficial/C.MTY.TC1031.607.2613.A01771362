// Pamelea Hernández
// A01771362
// main.cpp
// Matrículas del grupo en dos tablas hash: encadenamiento y sondeo lineal.
// Ejecuta el escenario de 6 pasos y escribe encadenamiento.out y sondeo.out (además de la pantalla).
// Al final genera la tabla de comparación de funciones hash en comparacion_hash.out.
//
// Compilar:  g++ -std=c++17 -Wall -O2 main.cpp -o hash
// Ejecutar:  ./hash            (lee Students.csv de la carpeta actual)
//            ./hash otro.csv

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Hash.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

using namespace std;

// Lee las matrículas en el orden del archivo (una por línea, sin encabezado).
vector<string> leerMatriculas(const string& ruta) {
    ifstream archivo(ruta);
    vector<string> matriculas;
    string linea;
    while (getline(archivo, linea)) {
        // Quitar espacios y '\r' (archivos guardados en Windows).
        while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' ' || linea.back() == '\t'))
            linea.pop_back();
        size_t inicio = linea.find_first_not_of(" \t");
        if (inicio == string::npos) continue;
        matriculas.push_back(linea.substr(inicio));
    }
    return matriculas;
}

// Escribe el mismo texto en pantalla y en el archivo.
void emitir(ofstream& archivo, const string& texto) {
    cout << texto;
    archivo << texto;
}

string titulo(const string& texto) {
    return "\n==================================================\n" + texto +
           "\n==================================================\n";
}

string textoTabla(const TablaEncadenamiento& t) { ostringstream s; t.imprimir(s); return s.str(); }
string textoTabla(const TablaSondeoLineal& t) { ostringstream s; t.imprimir(s); return s.str(); }
string textoEstadisticas(const TablaEncadenamiento& t) { ostringstream s; t.imprimirEstadisticas(s); return s.str(); }
string textoEstadisticas(const TablaSondeoLineal& t) { ostringstream s; t.imprimirEstadisticas(s); return s.str(); }

// ---------- Comparación de funciones hash (sin bajas) ----------
void compararFunciones(const vector<string>& matriculas) {
    struct Fila { string nombre; FuncionHash f; };
    vector<Fila> funciones = {
        {"h(k) = numero mod m", hashModulo},
        {"Polinomial base 31 (con la A)", hashPolinomial31},
        {"La mia (fmix64 de MurmurHash3, luego mod m)", hashPropio},
    };
    ostringstream s;
    s << titulo("Comparacion de funciones hash (28 matriculas, sin bajas)");
    s << left << setw(46) << "Funcion" << setw(5) << "m" << setw(8) << "Vacias"
      << setw(17) << "Lista mas larga" << setw(18) << "Bloque mas largo"
      << setw(14) << "Prom. encad." << "Prom. sondeo\n";
    for (const Fila& fila : funciones) {
        for (int m : {31, 67}) {
            TablaEncadenamiento enc(m, fila.f);
            TablaSondeoLineal son(m, fila.f);
            for (const string& mat : matriculas) { enc.insertar(mat); son.insertar(mat); }
            auto e = enc.estadisticas();
            auto so = son.estadisticas();
            s << left << setw(46) << fila.nombre << setw(5) << m << setw(8) << e.vacias
              << setw(17) << e.listaMasLarga << setw(18) << so.bloqueMasLargo
              << fixed << setprecision(2) << setw(14) << e.promedioExitosa
              << so.promedioExitosa << "\n";
            s.unsetf(ios::fixed);
        }
    }
    s << "(Vacias y lista mas larga: encadenamiento. Bloque mas largo: sondeo lineal.)\n";

    ofstream archivo("comparacion_hash.out");
    emitir(archivo, s.str());
}

int main(int argc, char* argv[]) {
    string ruta = argc > 1 ? argv[1] : "Students.csv";
    vector<string> matriculas = leerMatriculas(ruta);
    if (matriculas.empty()) {
        cerr << "No se pudo leer " << ruta << " o esta vacio.\n";
        return 1;
    }

    ofstream outEnc("encadenamiento.out");
    ofstream outSon("sondeo.out");

    const int M = 31;
    TablaEncadenamiento enc(M, hashModulo);
    TablaSondeoLineal son(M, hashModulo);
    TablaSondeoLineal sonSinLapidas(M, hashModulo, true);   // modo de prueba para el paso 3

    // ---------- Paso 1: cargar ----------
    {
        ostringstream e, s;
        for (const string& mat : matriculas) {
            enc.insertar(mat);
            son.insertar(mat);
            sonSinLapidas.insertar(mat);
        }
        e << titulo("ENCADENAMIENTO - Paso 1: cargar " + ruta + " con m = 31 (" +
                    to_string(matriculas.size()) + " matriculas)");
        e << textoTabla(enc) << "\nEstadisticas:\n" << textoEstadisticas(enc);
        s << titulo("SONDEO LINEAL - Paso 1: cargar " + ruta + " con m = 31 (" +
                    to_string(matriculas.size()) + " matriculas)");
        s << textoTabla(son) << "\nEstadisticas:\n" << textoEstadisticas(son);
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    // ---------- Paso 2: bajas ----------
    const vector<string> bajas = {"A01287161", "A01287044", "A00844802"};
    {
        ostringstream e, s;
        e << titulo("ENCADENAMIENTO - Paso 2: bajas");
        s << titulo("SONDEO LINEAL - Paso 2: bajas (con lapidas)");
        for (const string& mat : bajas) {
            auto re = enc.eliminar(mat);
            auto rs = son.eliminar(mat);
            sonSinLapidas.eliminar(mat);
            e << "Baja " << mat << ": " << (re.exito ? "eliminada" : "no estaba")
              << " de la lista [" << re.casilla << "], " << re.comparaciones << " comparaciones\n";
            s << "Baja " << mat << ": " << (rs.exito ? "casilla [" + to_string(rs.casilla) + "] marcada BORRADA" : "no estaba")
              << ", " << rs.sondeos << " sondeos\n";
        }
        e << "\n" << textoTabla(enc);
        s << "\n" << textoTabla(son);
        s << "\nModo sin lapidas (misma carga y mismas bajas, las casillas quedan VACIA):\n"
          << textoTabla(sonSinLapidas);
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    // ---------- Paso 3: búsquedas ----------
    const vector<string> busquedas = {"A01724225", "A00846007", "A00844457",
                                      "A00845422", "A00843645", "A01287161"};
    {
        ostringstream e, s;
        e << titulo("ENCADENAMIENTO - Paso 3: busquedas");
        s << titulo("SONDEO LINEAL - Paso 3: busquedas");
        s << "Con lapidas:\n";
        for (const string& mat : busquedas) {
            auto re = enc.buscar(mat);
            auto rs = son.buscar(mat);
            e << "Buscar " << mat << " (h=" << enc.casillaDe(mat) << "): "
              << (re.exito ? "ENCONTRADA en la lista [" + to_string(re.casilla) + "]" : "NO ENCONTRADA")
              << ", " << re.comparaciones << " comparaciones\n";
            s << "  Buscar " << mat << " (h=" << son.casillaDe(mat) << "): "
              << (rs.exito ? "ENCONTRADA en [" + to_string(rs.casilla) + "]" : "NO ENCONTRADA")
              << ", " << rs.sondeos << " sondeos\n";
        }
        s << "\nSin lapidas (modo de prueba):\n";
        int fallanInscritas = 0;
        for (const string& mat : busquedas) {
            auto rs = sonSinLapidas.buscar(mat);
            bool inscrita = son.buscar(mat).exito;   // la respuesta correcta
            if (inscrita && !rs.exito) ++fallanInscritas;
            s << "  Buscar " << mat << " (h=" << sonSinLapidas.casillaDe(mat) << "): "
              << (rs.exito ? "ENCONTRADA en [" + to_string(rs.casilla) + "]" : "NO ENCONTRADA")
              << ", " << rs.sondeos << " sondeos"
              << (inscrita && !rs.exito ? "   <-- ERROR: si esta inscrita" : "") << "\n";
        }
        s << "Busquedas de alumnos inscritos que fallan sin lapidas: " << fallanInscritas << "\n";
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    // ---------- Paso 4: altas ----------
    const vector<string> altas = {"A00846007", "A01700026", "A01287161", "A01700009"};
    {
        ostringstream e, s;
        e << titulo("ENCADENAMIENTO - Paso 4: altas");
        s << titulo("SONDEO LINEAL - Paso 4: altas (con lapidas)");
        for (const string& mat : altas) {
            auto re = enc.insertar(mat);
            e << "Alta " << mat << " (h=" << enc.casillaDe(mat) << "): "
              << (re.exito ? "INSERTADA en la lista [" + to_string(re.casilla) + "]"
                           : "RECHAZADA (ya esta en la lista [" + to_string(re.casilla) + "])")
              << ", " << re.comparaciones << " comparaciones\n";

            auto rs = son.insertar(mat);
            s << "Alta " << mat << " (h=" << son.casillaDe(mat) << "): "
              << (rs.exito ? "INSERTADA en [" + to_string(rs.casilla) + "]"
                           : "RECHAZADA (ya esta en [" + to_string(rs.casilla) + "])")
              << ", " << rs.sondeos << " sondeos\n";
        }
        e << "\n" << textoTabla(enc);
        s << "\n" << textoTabla(son);
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    // ---------- Paso 5: estadísticas ----------
    {
        ostringstream e, s;
        e << titulo("ENCADENAMIENTO - Paso 5: estadisticas") << textoEstadisticas(enc);
        s << titulo("SONDEO LINEAL - Paso 5: estadisticas") << textoEstadisticas(son);
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    // ---------- Paso 6: rehash a m = 67 ----------
    {
        enc.rehash(67);
        son.rehash(67);
        ostringstream e, s;
        e << titulo("ENCADENAMIENTO - Paso 6: rehash a m = 67")
          << textoTabla(enc) << "\nEstadisticas:\n" << textoEstadisticas(enc);
        s << titulo("SONDEO LINEAL - Paso 6: rehash a m = 67")
          << textoTabla(son) << "\nEstadisticas:\n" << textoEstadisticas(son);
        emitir(outEnc, e.str());
        emitir(outSon, s.str());
    }

    compararFunciones(matriculas);
    return 0;
}
