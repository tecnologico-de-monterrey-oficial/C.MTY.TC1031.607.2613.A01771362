/*
 * Evidencia 3 - Analizador de incidentes de seguridad (C++17)
 * Lee la bitacora JSON, valida los registros y usa estructuras propias:
 *   - MaxHeap / MinHeap (Heap.h) y Heap Sort (HeapSort.h) para ordenar
 *   - BST con contador (BST.h) para contar y buscar IPs
 *   - MaxHeap de pares (IP, registros) para el top 10
 * No usa priority_queue, make_heap, sort, set, map ni unordered_map.
 */

#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "BST.h"
#include "Heap.h"
#include "HeapSort.h"
#include "JsonReader.h"
#include "Registro.h"

using namespace std;

struct Invalido {
    size_t objeto = 0;   // numero de objeto en el arreglo JSON (desde 1)
    size_t linea = 0;    // linea del archivo
    string motivo;
};

// Par (IP, numero de registros) para el top 10.
struct ConteoIP {
    uint32_t ip = 0;
    size_t count = 0;
};

// Prioridad del top 10: mas registros primero; en empate, la IP numericamente menor.
struct MasRegistros {
    bool operator()(const ConteoIP& a, const ConteoIP& b) const {
        if (a.count != b.count) return a.count > b.count;
        return a.ip < b.ip;
    }
};

// ------------------------- Utilidades de entrada -------------------------

string trim(const string& s) {
    size_t begin = s.find_first_not_of(" \t\r\n");
    if (begin == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(begin, end - begin + 1);
}

// Lee una linea completa. Regresa false si se acabo la entrada (EOF).
bool readLine(const string& prompt, string& result) {
    cout << prompt;
    if (!getline(cin, result)) return false;
    result = trim(result);
    return true;
}

// Pide un entero en [minValue, maxValue]; repite hasta que sea valido. false en EOF.
bool readOption(const string& prompt, int minValue, int maxValue, int& value) {
    string text;
    while (true) {
        if (!readLine(prompt, text)) return false;
        if (!digitsOnly(text) || text.size() > 3) {
            cout << "  Entrada invalida: escribe un numero entre " << minValue
                 << " y " << maxValue << ".\n";
            continue;
        }
        value = stoi(text);
        if (value < minValue || value > maxValue) {
            cout << "  Opcion fuera de rango (" << minValue << "-" << maxValue << ").\n";
            continue;
        }
        return true;
    }
}

// ------------------------- Lectura del archivo -------------------------

// Lee el JSON linea por linea. Los validos van a 'registros', los demas a 'invalidos'.
// O(L) donde L es el tamano del archivo.
bool loadLog(const string& path, vector<Registro>& registros,
             vector<Invalido>& invalidos, size_t& leidos) {
    ifstream in(path);
    if (!in) return false;
    string line;
    size_t lineNumber = 0;
    leidos = 0;
    vector<JsonField> fields;
    while (getline(in, line)) {
        ++lineNumber;
        string t = trim(line);
        if (t.empty() || t == "[" || t == "]" || t == "],") continue;
        ++leidos;
        Registro r;
        string motivo;
        if (!parseJsonLine(t, fields)) {
            invalidos.push_back({leidos, lineNumber, "JSON mal formado"});
        } else if (!buildRegistro(fields, r, motivo)) {
            invalidos.push_back({leidos, lineNumber, motivo});
        } else {
            registros.push_back(r);
        }
    }
    return true;
}

void printReadReport(const string& path, size_t leidos, const vector<Registro>& registros,
                     const vector<Invalido>& invalidos) {
    cout << "\n=== Lectura de " << path << " ===\n";
    cout << "Registros leidos:   " << leidos << '\n';
    cout << "Registros validos:  " << registros.size() << '\n';
    cout << "Registros invalidos: " << invalidos.size() << '\n';
    for (size_t i = 0; i < invalidos.size(); ++i) {
        cout << "  - Registro #" << invalidos[i].objeto << " (linea " << invalidos[i].linea
             << "): " << invalidos[i].motivo << '\n';
    }
}

// ------------------------- Opciones 1 y 2 -------------------------

const char* predictionText(int p) {
    switch (p) {
        case 1: return "aprox. igual";
        case 2: return "aprox. el doble";
        case 3: return "un poco mas del doble";
        default: return "aprox. cuatro veces";
    }
}

// Clasifica la razon comparaciones(2n) / comparaciones(n) en las 4 opciones.
int classifyRatio(double ratio) {
    if (ratio < 1.5) return 1;
    if (ratio < 2.05) return 2;
    if (ratio < 3.0) return 3;
    return 4;
}

bool writeOutput(const string& path, const vector<Registro>& v) {
    ofstream out(path);
    if (!out) return false;
    for (size_t i = 0; i < v.size(); ++i) out << formatRegistro(v[i]) << '\n';
    return static_cast<bool>(out);
}

// descending = true -> MaxHeap (mayor a menor); false -> MinHeap (menor a mayor)
bool sortOption(const vector<Registro>& registros, bool descending) {
    const string outPath = descending ? "output608-1.out" : "output608-2.out";
    cout << "\n=== Ordenar de " << (descending ? "mayor a menor (MaxHeap)" : "menor a mayor (MinHeap)")
         << " ===\n";
    cout << "Prediccion: si el archivo tuviera el DOBLE de registros, el numero de comparaciones...\n"
         << "  1) seria aprox. igual\n  2) seria aprox. el doble\n"
         << "  3) seria un poco mas del doble\n  4) seria aprox. cuatro veces\n";
    int prediction = 0;
    if (!readOption("Tu prediccion (1-4): ", 1, 4, prediction)) return false;

    HeapSortStats stats;
    vector<Registro> sorted;
    auto start = chrono::steady_clock::now();
    if (descending) sorted = heapSort(registros, MayorPrimero(), stats);
    else sorted = heapSort(registros, MenorPrimero(), stats);
    auto end = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(end - start).count();

    // Verificacion del orden (no se cuenta en las comparaciones del heap).
    bool ok = true;
    for (size_t i = 0; i + 1 < sorted.size() && ok; ++i)
        ok = descending ? !(sorted[i] < sorted[i + 1]) : !(sorted[i + 1] < sorted[i]);

    // Experimento: mismo ordenamiento con el doble de registros (el arreglo repetido 2 veces).
    vector<Registro> doubled(registros);
    for (size_t i = 0; i < registros.size(); ++i) doubled.push_back(registros[i]);
    HeapSortStats stats2;
    if (descending) heapSort(doubled, MayorPrimero(), stats2);
    else heapSort(doubled, MenorPrimero(), stats2);
    double ratio = stats.comparisons ? static_cast<double>(stats2.comparisons) / stats.comparisons : 0.0;
    int real = classifyRatio(ratio);

    bool written = writeOutput(outPath, sorted);

    cout << fixed << setprecision(3);
    cout << "\nRegistros ordenados:        " << sorted.size() << '\n';
    cout << "Tiempo de ejecucion:        " << ms << " ms\n";
    cout << "Comparaciones:              " << stats.comparisons << '\n';
    cout << "Altura del heap (n = " << registros.size() << "): " << stats.heightFull
         << " niveles  (floor(log2 n) + 1)\n";
    cout << "Orden verificado:           " << (ok ? "correcto" : "INCORRECTO") << '\n';
    cout << "Con 2n = " << doubled.size() << " registros: " << stats2.comparisons
         << " comparaciones (razon " << setprecision(2) << ratio << "x)\n";
    cout << "Tu prediccion: " << predictionText(prediction) << " | Resultado: "
         << predictionText(real) << " -> "
         << (prediction == real ? "COINCIDIO" : "NO coincidio") << '\n';
    double n = static_cast<double>(registros.size());
    double theory = n > 1 ? 2.0 * (1.0 + 1.0 / log2(n)) : 2.0;
    cout << "Teoria: Heap Sort es O(n log n); (2n log 2n)/(n log n) = 2(1 + 1/log2 n) = "
         << theory << "x,\n        es decir, un poco mas del doble.\n";
    if (written) cout << "Archivo generado: " << outPath << '\n';
    else cout << "ERROR: no se pudo escribir " << outPath << '\n';
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    return true;
}

// ------------------------- Opcion 3 -------------------------

void top10(const BST<uint32_t>& ips) {
    Heap<ConteoIP, MasRegistros> heap;
    ips.inorder([&heap](const uint32_t& ip, size_t count) { heap.push({ip, count}); });
    cout << "\n=== Top 10 de IPs con mas registros ===\n";
    cout << "(" << heap.size() << " IPs distintas insertadas en el MaxHeap, altura "
         << heap.height() << ")\n\n";
    cout << left << setw(7) << "Lugar" << setw(18) << "IP" << "Registros\n";
    cout << "---------------------------------\n";
    size_t lastCount = 0;
    int place = 0;
    while (!heap.empty() && place < 10) {
        ConteoIP c = heap.top();
        heap.pop();
        ++place;
        cout << left << setw(7) << place << setw(18) << ipToString(c.ip) << c.count;
        if (c.count == lastCount) cout << "  (empate: va despues por IP mayor)";
        cout << '\n';
        lastCount = c.count;
    }
    cout << right;
    size_t extra = 0;
    while (!heap.empty() && heap.top().count == lastCount) {
        ++extra;
        heap.pop();
    }
    if (place == 10 && extra > 0) {
        cout << "\nAviso: hay empate en el lugar 10. Hay " << extra << " IP" << (extra > 1 ? "s" : "")
             << " mas con " << lastCount << " registros fuera del top 10.\n";
    }
    cout << "Comparaciones del heap: " << heap.comparisons() << '\n';
}

// ------------------------- Opcion 4 -------------------------

bool searchOption(const BST<uint32_t>& ips) {
    cout << "\n=== Busqueda por IP (BST) ===\n";
    string text;
    uint32_t value = 0;
    while (true) {
        if (!readLine("IP a buscar (ej. 10.14.9.200, Enter vacio para regresar): ", text)) return false;
        if (text.empty()) return true;
        if (parseIP(text, value)) break;
        cout << "  IP invalida: deben ser 4 numeros de 0 a 255 separados por punto.\n";
    }
    size_t comparisons = 0;
    size_t count = ips.search(value, comparisons);
    if (count > 0) cout << "La IP " << ipToString(value) << " aparece " << count << (count == 1 ? " vez" : " veces") << " en el archivo.\n";
    else cout << "No hay registros para la IP " << ipToString(value) << ".\n";
    size_t n = ips.size();
    int ideal = n > 0 ? static_cast<int>(ceil(log2(static_cast<double>(n)))) : 0;
    cout << "Comparaciones en la busqueda: " << comparisons << '\n';
    cout << "Altura actual del BST:        " << ips.height() << " niveles\n";
    cout << "IPs distintas (n):            " << n << " -> ceil(log2 n) = " << ideal << '\n';
    cout << "El BST es " << fixed << setprecision(2)
         << (ideal ? static_cast<double>(ips.height()) / ideal : 0.0)
         << " veces mas alto que el ideal balanceado.\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    return true;
}

// ------------------------- Programa principal -------------------------

int main(int argc, char* argv[]) {
    vector<string> candidates;
    if (argc > 1) candidates.push_back(argv[1]);
    candidates.push_back("data/log608-3.json");
    candidates.push_back("data/log607-3.json");
    candidates.push_back("log608-3.json");
    candidates.push_back("log607-3.json");

    vector<Registro> registros;
    vector<Invalido> invalidos;
    size_t leidos = 0;
    string path;
    bool loaded = false;
    for (size_t i = 0; i < candidates.size() && !loaded; ++i) {
        if (loadLog(candidates[i], registros, invalidos, leidos)) { loaded = true; path = candidates[i]; }
        else if (i == 0 && argc > 1) cout << "No se pudo abrir " << argv[1] << "; se busca en data/.\n";
    }
    while (!loaded) {
        cout << "No se encontro la bitacora JSON.\n";
        if (!readLine("Ruta del archivo (Enter vacio para salir): ", path) || path.empty()) return 0;
        loaded = loadLog(path, registros, invalidos, leidos);
    }
    printReadReport(path, leidos, registros, invalidos);

    // El BST de IPs se construye UNA sola vez, al leer el archivo.
    BST<uint32_t> ips;
    for (size_t i = 0; i < registros.size(); ++i) ips.insert(registros[i].ipNum);
    cout << "BST de IPs construido: " << ips.size() << " IPs distintas, altura "
         << ips.height() << ".\n";

    while (true) {
        cout << "\n========== MENU ==========\n"
             << "1. Ordenar de mayor a menor (MaxHeap) -> output608-1.out\n"
             << "2. Ordenar de menor a mayor (MinHeap) -> output608-2.out\n"
             << "3. Top 10 de IPs con mas registros\n"
             << "4. Buscar una IP (BST)\n"
             << "5. Salir\n";
        int option = 0;
        if (!readOption("Opcion: ", 1, 5, option)) break;
        bool keepGoing = true;
        if (option == 1) keepGoing = sortOption(registros, true);
        else if (option == 2) keepGoing = sortOption(registros, false);
        else if (option == 3) top10(ips);
        else if (option == 4) keepGoing = searchOption(ips);
        else break;
        if (!keepGoing) break;
    }
    cout << "\nFin del programa.\n";
    return 0;
}