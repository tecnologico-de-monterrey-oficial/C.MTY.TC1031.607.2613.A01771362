/*
 * tests.cpp - Pruebas de la Parte A (Heap, Heap Sort, BST) y de validaciones.
 * Cada caso imprime: descripcion | esperado | obtenido | OK/FALLA.
 * Al final corre el experimento del BST con IPs insertadas en orden.
 */

#include <cmath>
#include <fstream>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "BST.h"
#include "Heap.h"
#include "HeapSort.h"
#include "JsonReader.h"
#include "Registro.h"

using namespace std;

int passed = 0, failed = 0;

void check(const string& name, const string& expected, const string& obtained) {
    bool ok = expected == obtained;
    (ok ? passed : failed)++;
    cout << (ok ? "[OK]    " : "[FALLA] ") << name << "\n          esperado: " << expected
         << " | obtenido: " << obtained << '\n';
}

string str(long long v) { return to_string(v); }
string yesNo(bool b) { return b ? "si" : "no"; }

template <typename T>
string join(const vector<T>& v) {
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += (i ? " " : "") + to_string(v[i]);
    return s.empty() ? "(vacio)" : s;
}

template <typename H>
string drain(H& h) {
    string s;
    while (!h.empty()) { s += (s.empty() ? "" : " ") + to_string(h.top()); h.pop(); }
    return s.empty() ? "(vacio)" : s;
}

void testHeap() {
    cout << "\n=== HEAP (MaxHeap / MinHeap con la misma clase) ===\n";
    MaxHeap<int> empty;
    check("Heap vacio: size, empty, height", "0 si 0",
          str(empty.size()) + " " + yesNo(empty.empty()) + " " + str(empty.height()));
    string msg = "sin excepcion";
    try { empty.top(); } catch (const underflow_error&) { msg = "underflow_error"; }
    check("top() en heap vacio lanza excepcion", "underflow_error", msg);
    msg = "sin excepcion";
    try { empty.pop(); } catch (const underflow_error&) { msg = "underflow_error"; }
    check("pop() en heap vacio lanza excepcion", "underflow_error", msg);

    MaxHeap<int> one;
    one.push(42);
    check("Un elemento: top y height", "42 1", str(one.top()) + " " + str(one.height()));
    one.pop();
    check("Un elemento: despues de pop queda vacio", "si", yesNo(one.empty()));

    MaxHeap<int> mx;
    MinHeap<int> mn;
    int values[] = {5, 3, 8, 1, 9, 2, 7, 5, 0};
    for (int v : values) { mx.push(v); mn.push(v); }
    check("MaxHeap conserva la propiedad de heap", "si", yesNo(mx.isValid()));
    check("MaxHeap extrae de mayor a menor (con duplicado 5)", "9 8 7 5 5 3 2 1 0", drain(mx));
    check("MinHeap extrae de menor a mayor (misma clase)", "0 1 2 3 5 5 7 8 9", drain(mn));

    // Alturas: floor(log2 n) + 1
    string expected, obtained;
    int sizes[] = {1, 2, 3, 4, 7, 8, 15, 16, 7301};
    for (int n : sizes) {
        MaxHeap<int> h;
        for (int i = 0; i < n; ++i) h.push(i);
        expected += str(static_cast<int>(floor(log2(n))) + 1) + " ";
        obtained += str(h.height()) + " ";
    }
    check("height() para n = 1,2,3,4,7,8,15,16,7301", expected, obtained);

    // sift-down debe elegir al hijo de MAYOR prioridad
    MaxHeap<int> sd;
    int seq[] = {10, 9, 8, 1};
    for (int v : seq) sd.push(v);          // arreglo: 10 9 8 1
    sd.pop();                              // queda 1 en la raiz con hijos 9 y 8 -> sube 9
    check("sift-down elige al hijo mayor (despues de pop top = 9)", "9", str(sd.top()));
    MaxHeap<int> sd2;
    int seq2[] = {20, 9, 10, 1};
    for (int v : seq2) sd2.push(v);        // arreglo: 20 9 10 1
    sd2.pop();                             // raiz 1, hijos 9 y 10 -> debe subir 10 (derecho)
    check("sift-down elige al hijo derecho si es mayor", "10 si", str(sd2.top()) + " " + yesNo(sd2.isValid()));

    // Entradas ya ordenadas (peor caso de sift-up en MaxHeap: cada push sube hasta la raiz).
    MaxHeap<int> asc;
    for (int i = 1; i <= 1000; ++i) asc.push(i);
    check("1000 elementos ascendentes: valido y top = 1000", "si 1000", yesNo(asc.isValid()) + " " + str(asc.top()));
    long long expectedComps = 0;
    for (int i = 1; i <= 1000; ++i) expectedComps += static_cast<long long>(floor(log2(i)));
    check("Contador de comparaciones de sift-up (1000 ascendentes)", str(expectedComps), str(asc.comparisons()));
    asc.resetComparisons();
    check("resetComparisons()", "0", str(asc.comparisons()));

    MinHeap<string> words;
    string w[] = {"pera", "uva", "kiwi", "anona", "mango"};
    for (const string& s : w) words.push(s);
    string out;
    while (!words.empty()) { out += words.top() + " "; words.pop(); }
    check("MinHeap<string> (plantilla con otro tipo)", "anona kiwi mango pera uva ", out);
}

void testHeapSort() {
    cout << "\n=== HEAP SORT ===\n";
    HeapSortStats st;
    vector<int> e;
    check("Arreglo vacio", "(vacio) 0", join(heapSort(e, MenorPrimero(), st)) + " " + str(st.comparisons));
    vector<int> one = {7};
    check("Un elemento", "7", join(heapSort(one, MenorPrimero(), st)));
    vector<int> v = {4, -2, 9, 4, 0, -2, 15, 3};
    check("Ascendente con negativos y duplicados (MinHeap)", "-2 -2 0 3 4 4 9 15", join(heapSort(v, MenorPrimero(), st)));
    check("Descendente (MaxHeap)", "15 9 4 4 3 0 -2 -2", join(heapSort(v, MayorPrimero(), st)));
    vector<int> same(6, 1);
    check("Todos iguales", "1 1 1 1 1 1", join(heapSort(same, MenorPrimero(), st)));
    vector<int> big;
    for (int i = 2000; i > 0; --i) big.push_back(i);
    vector<int> r = heapSort(big, MenorPrimero(), st);
    bool sorted = true;
    for (size_t i = 0; i + 1 < r.size(); ++i) if (r[i] > r[i + 1]) sorted = false;
    double bound = 2.0 * 2000 * log2(2000.0) * 1.5;
    check("2000 descendentes quedan ordenados y comparaciones <= 3 n log2 n", "si si",
          yesNo(sorted) + " " + yesNo(st.comparisons <= bound));
    check("Altura del heap con 2000 elementos", "11", str(st.heightFull));
}

void testBST() {
    cout << "\n=== BST CON CONTADOR ===\n";
    BST<uint32_t> t;
    size_t comps = 99;
    // Primero se busca y DESPUES se lee 'comps': en una sola expresion el orden de
    // evaluacion de los operandos de + no esta garantizado en C++.
    size_t found = t.search(5, comps);
    check("BST vacio: size, height, search", "0 0 0 0",
          str(t.size()) + " " + str(t.height()) + " " + str(found) + " " + str(comps));
    t.insert(50);
    found = t.search(50, comps);
    check("Un nodo: size, height, search(50)", "1 1 1", str(t.size()) + " " + str(t.height()) + " " + str(found));
    t.insert(50); t.insert(50);
    found = t.search(50, comps);
    check("Llave repetida incrementa contador, no crea nodo", "3 1", str(found) + " " + str(t.size()));
    uint32_t keys[] = {30, 70, 20, 40, 60, 80};
    for (uint32_t k : keys) t.insert(k);
    check("Arbol balanceado de 7 nodos: height", "3", str(t.height()));
    size_t c = t.search(80, comps);
    check("search(80): contador y comparaciones (50 -> 70 -> 80)", "1 3", str(c) + " " + str(comps));
    c = t.search(65, comps);
    check("search(65) inexistente: 0 y solo recorre una rama", "0 3", str(c) + " " + str(comps));
    string in;
    t.inorder([&in](const uint32_t& k, size_t n) { in += to_string(k) + "x" + to_string(n) + " "; });
    check("Inorden ascendente con contadores", "20x1 30x1 40x1 50x3 60x1 70x1 80x1 ", in);

    BST<uint32_t> line;
    for (uint32_t k = 1; k <= 100; ++k) line.insert(k);
    line.search(100, comps);
    check("100 llaves en orden: degenera en lista (height = n)", "100 100", str(line.height()) + " " + str(comps));
}

void testIPsAndValidation() {
    cout << "\n=== IPs Y VALIDACIONES ===\n";
    uint32_t a = 0, b = 0;
    parseIP("10.14.9.200", a);
    parseIP("10.14.100.3", b);
    check("Numerico: 10.14.9.200 < 10.14.100.3", "si", yesNo(a < b));
    check("Como texto daria lo contrario (error a evitar)", "no", yesNo(string("10.14.9.200") < string("10.14.100.3")));
    check("ipToString(parseIP(x)) == x", "10.14.9.200", ipToString(a));
    uint32_t x = 0;
    check("IP 0.0.0.0 y 255.255.255.255 validas", "si si",
          yesNo(parseIP("0.0.0.0", x)) + " " + yesNo(parseIP("255.255.255.255", x)));
    check("IPs invalidas: 10.14.256.7 / 10.14.12 / 1.2.3.4.5 / 1..2.3 / a.b.c.d / vacia",
          "no no no no no no",
          yesNo(parseIP("10.14.256.7", x)) + " " + yesNo(parseIP("10.14.12", x)) + " " +
          yesNo(parseIP("1.2.3.4.5", x)) + " " + yesNo(parseIP("1..2.3", x)) + " " +
          yesNo(parseIP("a.b.c.d", x)) + " " + yesNo(parseIP("", x)));
    check("Feb 29: 2024 bisiesto si, 2025 no; Apr tiene 30", "29 28 30",
          str(daysInMonth(2, 2024)) + " " + str(daysInMonth(2, 2025)) + " " + str(daysInMonth(4, 2026)));
    int s = 0;
    check("Horas: 00:00:00 y 23:59:59 validas, 25:10:03 y 12:60:00 no", "si si no no",
          yesNo(parseTime("00:00:00", s)) + " " + yesNo(parseTime("23:59:59", s)) + " " +
          yesNo(parseTime("25:10:03", s)) + " " + yesNo(parseTime("12:60:00", s)));

    vector<JsonField> f;
    Registro r;
    string motivo;
    string casos[] = {
        R"({"month": "Feb", "day": 30, "year": 2025, "time": "08:14:22", "ip": "10.14.88.41", "message": "Account Lockout"},)",
        R"({"month": "Set", "day": 14, "year": 2025, "time": "11:02:09", "ip": "192.168.3.77", "message": "X"},)",
        R"({"month": "Aug", "day": 9, "year": 2025, "time": "19:45:00", "message": "Malware"},)",
        R"({"month": "Dec", "day": 18, "year": 2025, "time": "22:08:47", "ip": "192.168.51.9", "message": ""},)",
        R"({"month": "Nov", "day": "13", "year": 2024, "time": "04:46:01", "ip": "10.1.1.1", "message": "X"},)",
        R"({"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.14.131", "message": "SQL \"Injection\""})"};
    string esperado[] = {"dia imposible: Feb 30 2025", "mes inexistente: \"Set\"", "falta el campo 'ip'",
                         "mensaje vacio", "'day' no es numero", "valido"};
    for (int i = 0; i < 6; ++i) {
        string obtained;
        if (!parseJsonLine(casos[i], f)) obtained = "JSON mal formado";
        else if (!buildRegistro(f, r, motivo)) obtained = motivo;
        else obtained = "valido";
        check("Registro JSON #" + str(i + 1), esperado[i], obtained);
    }
    check("Escapes \\\" en el mensaje", "SQL \"Injection\"", r.message);
    check("Linea que no es JSON", "no", yesNo(parseJsonLine("{\"month\": \"Nov\" \"day\": 1}", f)));
}

void testOrden() {
    cout << "\n=== ORDEN DE REGISTROS (IP, fecha, hora, mensaje) ===\n";
    auto make = [](const string& line) {
        vector<JsonField> f; Registro r; string m;
        parseJsonLine(line, f); buildRegistro(f, r, m);
        return r;
    };
    Registro a = make(R"({"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.9.200", "message": "B"})");
    Registro b = make(R"({"month": "Jan", "day": 1, "year": 2024, "time": "00:00:00", "ip": "10.14.100.3", "message": "A"})");
    Registro c = make(R"({"month": "Nov", "day": 13, "year": 2024, "time": "04:46:01", "ip": "10.14.9.200", "message": "A"})");
    Registro d = make(R"({"month": "Dec", "day": 1, "year": 2023, "time": "23:00:00", "ip": "10.14.9.200", "message": "Z"})");
    check("IP menor numericamente va primero aunque su fecha sea posterior", "si", yesNo(a < b));
    check("Misma IP: fecha anterior va primero (Dec 2023 < Nov 2024)", "si", yesNo(d < a));
    check("Misma IP, fecha y hora: desempate por mensaje (A < B)", "si no", yesNo(c < a) + " " + yesNo(a < c));
    vector<Registro> v = {a, b, c, d};
    HeapSortStats st;
    vector<Registro> s = heapSort(v, MenorPrimero(), st);
    string got;
    for (const Registro& r : s) got += r.ip + "/" + r.message + " ";
    check("Heap Sort de registros con empates", "10.14.9.200/Z 10.14.9.200/A 10.14.9.200/B 10.14.100.3/A ", got);
}

void experimentoBST(const string& path) {
    cout << "\n=== EXPERIMENTO: BST con IPs del archivo en orden de llegada vs. ordenadas ===\n";
    vector<Registro> regs;
    ifstream in(path);
    if (!in) { cout << "(no se encontro " << path << ", se omite el experimento)\n"; return; }
    string line;
    vector<JsonField> f;
    while (getline(in, line)) {
        Registro r; string m;
        if (parseJsonLine(line, f) && buildRegistro(f, r, m)) regs.push_back(r);
    }
    BST<uint32_t> llegada;
    for (const Registro& r : regs) llegada.insert(r.ipNum);
    vector<uint32_t> sorted;
    llegada.inorder([&sorted](const uint32_t& k, size_t) { sorted.push_back(k); });
    BST<uint32_t> ordenado;
    for (uint32_t k : sorted) ordenado.insert(k);
    size_t n = llegada.size(), c1 = 0, c2 = 0;
    uint32_t last = sorted.empty() ? 0 : sorted.back();
    llegada.search(last, c1);
    ordenado.search(last, c2);
    int ideal = static_cast<int>(ceil(log2(static_cast<double>(n))));
    cout << "IPs distintas n = " << n << ", ceil(log2 n) = " << ideal << '\n';
    cout << "Orden de llegada:  altura " << llegada.height() << ", comparaciones para buscar "
         << ipToString(last) << ": " << c1 << '\n';
    cout << "IPs ya ordenadas:  altura " << ordenado.height() << ", comparaciones para buscar "
         << ipToString(last) << ": " << c2 << '\n';
    cout << "Conclusion: insertadas en orden, cada IP se cuelga a la derecha de la anterior y el\n"
         << "BST se convierte en una lista: altura n y busqueda O(n), igual que Quick Sort con\n"
         << "el pivote en un extremo de un arreglo ya ordenado (particiones n-1 / 0 -> O(n^2)).\n";
}

int main(int argc, char* argv[]) {
    testHeap();
    testHeapSort();
    testBST();
    testIPsAndValidation();
    testOrden();
    cout << "\nResumen: " << passed << " pruebas OK, " << failed << " fallas.\n";
    string path = "data/log608-3.json";
    if (argc > 1) path = argv[1];
    else if (!ifstream(path)) path = "data/log607-3.json";
    experimentoBST(path);
    return failed == 0 ? 0 : 1;
}