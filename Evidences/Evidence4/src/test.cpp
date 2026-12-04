/*
 * tests.cpp
 * Pruebas de cada estructura con datos hechos a mano cuyo resultado se
 * conoce, y el experimento B.3 sobre el archivo real.
 *
 * Uso: ./tests [archivo.csv]   (por defecto EuropeCities2026.csv)
 */
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Graph.h"
#include "HashExperiment.h"
#include "HashTable.h"
#include "Loader.h"
#include "MergeSort.h"
#include "MinHeap.h"
#include "Utils.h"

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& description) {
  if (condition) {
    ++passed;
    std::cout << "  [OK]    " << description << "\n";
  } else {
    ++failed;
    std::cout << "  [FALLA] " << description << "\n";
  }
}

void testUtils() {
  std::cout << "\nUtils\n";
  check(utils::normalize("Málaga") == "malaga", "Málaga -> malaga");
  check(utils::normalize("Östersund") == "ostersund",
        "Östersund -> ostersund");
  check(utils::normalize("Kraków") == "krakow", "Kraków -> krakow");
  check(utils::normalize("Łódź") == "lodz", "Łódź -> lodz");
  check(utils::normalize("ZÜRICH") == "zurich", "ZÜRICH -> zurich");
  check(utils::normalize("Santiago de Compostela") ==
            "santiago de compostela",
        "conserva espacios");
  int minutes = 0;
  check(utils::parseDuration("3:19", minutes) && minutes == 199,
        "3:19 = 199 min");
  check(utils::parseDuration("27:05", minutes) && minutes == 1625,
        "27:05 = 1625 min (horas > 24)");
  check(!utils::parseDuration("3:60", minutes), "3:60 es invalido");
  check(!utils::parseDuration("3:5", minutes), "3:5 es invalido");
  check(!utils::parseDuration("x:10", minutes), "x:10 es invalido");
  check(!utils::parseDuration(":10", minutes), ":10 es invalido");
  int km = 0;
  check(utils::parsePositiveInt("650", km) && km == 650, "650 km valido");
  check(!utils::parsePositiveInt("0", km), "0 km invalido");
  check(!utils::parsePositiveInt("-5", km), "-5 km invalido");
  check(!utils::parsePositiveInt("12.5", km), "12.5 km invalido");
  check(utils::formatMinutes(1625) == "27:05", "1625 min = 27:05");
}

void testHashTable() {
  std::cout << "\nTabla hash\n";
  HashTable table;
  // Horner con mod en cada paso: h("ab", 11) = ((97 % 11) * 31 + 98) % 11
  // = (9 * 31 + 98) % 11 = 377 % 11 = 3.
  check(table.hash("ab", 11) == 3, "h(\"ab\") con m = 11 es 3");

  std::vector<std::string> keys = {"lisboa", "madrid", "paris", "roma",
                                   "berlin", "viena",  "praga", "oslo",
                                   "bern"};
  for (int i = 0; i < 8; ++i) {
    table.insert(keys[i], i);
  }
  HashStats s = table.stats();
  check(s.m == 11 && s.n == 8 && s.rehashes == 0,
        "8 claves: m = 11, sin rehash (alfa = 0.727)");
  table.insert(keys[8], 8);
  s = table.stats();
  check(s.m == 23 && s.n == 9 && s.rehashes == 1,
        "9a clave: alfa = 0.818 > 0.75, rehash a 23 (primo >= 22)");
  check(!table.insert("madrid", 99), "no inserta claves repetidas");
  int comparisons = 0;
  bool allFound = true;
  for (int i = 0; i < 9; ++i) {
    if (table.search(keys[i], comparisons) != i) allFound = false;
  }
  check(allFound, "todas las claves se encuentran despues del rehash");
  check(table.search("atenas", comparisons) == -1, "clave ausente -> -1");
  table.search("madrid", comparisons);
  check(comparisons >= 1, "search regresa el numero de comparaciones");

  // Prueba de crecimiento: 11 -> 23 -> 47 -> 97.
  HashTable big;
  for (int i = 0; i < 40; ++i) {
    big.insert("ciudad" + std::to_string(i), i);
  }
  check(big.stats().m == 97 && big.stats().rehashes == 3,
        "40 claves: m = 97 tras 3 rehashes (11 -> 23 -> 47 -> 97)");
}

void testHeapAndSort() {
  std::cout << "\nMin-heap y Merge Sort\n";
  MinHeap<int> heap;
  for (int x : {5, 3, 8, 1, 9, 2}) heap.push(x);
  std::vector<int> out;
  while (!heap.empty()) out.push_back(heap.pop());
  check(out == std::vector<int>({1, 2, 3, 5, 8, 9}),
        "el heap saca en orden 1 2 3 5 8 9");

  std::vector<int> data = {4, 1, 3, 2};
  long long comparisons =
      sorting::mergeSort(data, [](int a, int b) { return a < b; });
  check(data == std::vector<int>({1, 2, 3, 4}), "Merge Sort ordena 4 1 3 2");
  check(comparisons == 5, "Merge Sort de 4 1 3 2 hace 5 comparaciones");
}

// Grafo pequeno hecho a mano (tiempos en minutos, distancias en km):
//
//   Ávila -> Bern    tren 60/100   carro 50/90
//   Ávila -> Cádiz   tren 50/50    carro -
//   Cádiz -> Bern    tren 20/30    carro -
//   Bern  -> Dover   tren 120/200  carro 100/150
//   Cádiz -> Dover   tren -        carro 300/60
//   Dover -> Ávila   tren -        carro 10/10
//   Évora -> Ávila   tren 10/10    carro -     (nadie llega a Évora)
Graph buildSmallGraph() {
  Graph g;
  int a = g.addCity("Ávila");
  int b = g.addCity("Bern");
  int c = g.addCity("Cádiz");
  int d = g.addCity("Dover");
  int e = g.addCity("Évora");
  const int none = Edge::kNone;
  // Se agregan en desorden a proposito: sortNeighbors los ordena.
  g.addEdge(a, {c, 50, 50, none, none});
  g.addEdge(a, {b, 60, 100, 50, 90});
  g.addEdge(c, {d, none, none, 300, 60});
  g.addEdge(c, {b, 20, 30, none, none});
  g.addEdge(b, {d, 120, 200, 100, 150});
  g.addEdge(d, {a, none, none, 10, 10});
  g.addEdge(e, {a, 10, 10, none, none});
  g.sortNeighbors();
  return g;
}

std::string names(const Graph& g, const std::vector<int>& path) {
  std::string text;
  for (int v : path) text += (text.empty() ? "" : ",") + g.city(v).name;
  return text;
}

void testGraph() {
  std::cout << "\nGrafo, BFS, DFS y Dijkstra (grafo hecho a mano)\n";
  Graph g = buildSmallGraph();
  int a = g.findCity("avila");
  int d = g.findCity("DOVER");
  check(a == 0 && g.findCity("Ávila") == 0, "avila y Ávila son la misma");
  check(g.findCity("Madrid") == -1, "ciudad inexistente -> -1");
  check(g.hasEdge(a, g.findCity("Bern")) && !g.hasEdge(g.findCity("Bern"), a),
        "el grafo es dirigido (Ávila->Bern existe, Bern->Ávila no)");
  check(g.neighbors(a)[0].to == g.findCity("Bern"),
        "vecinos de Ávila en orden alfabetico (Bern antes que Cádiz)");

  std::vector<int> order;
  std::vector<int> level;
  g.bfs(a, order, level);
  check(names(g, order) == "Ávila,Bern,Cádiz,Dover", "BFS desde Ávila");
  check(level[d] == 2 && level[g.findCity("Evora")] == -1,
        "niveles: Dover = 2, Évora no alcanzable");
  g.dfs(a, order);
  check(names(g, order) == "Ávila,Bern,Dover,Cádiz",
        "DFS preorden desde Ávila");

  PathResult r = g.dijkstra(a, d, Medium::kTrain, Metric::kKm);
  check(r.found && names(g, r.path) == "Ávila,Cádiz,Bern,Dover" &&
            r.totalKm == 280 && r.totalMinutes == 190 && r.legs == 3,
        "tren, mas corta: Ávila-Cádiz-Bern-Dover, 280 km, 3:10");
  // Traza: push A(0). pop A -> relaja Bern=100 y Cádiz=50. pop Cádiz ->
  // relaja Bern=80. pop Bern(80) -> relaja Dover=280. pop Bern(100):
  // obsoleta, se descarta. pop Dover(280): es el destino, termina.
  check(r.stats.pushes == 5 && r.stats.pops == 5 &&
            r.stats.discarded == 1 && r.stats.relaxations == 4,
        "contadores: 5 push, 5 pop, 1 descartado, 4 relajaciones");

  r = g.dijkstra(a, d, Medium::kTrain, Metric::kMinutes);
  check(r.found && names(g, r.path) == "Ávila,Bern,Dover" &&
            r.totalMinutes == 180 && r.totalKm == 300,
        "tren, mas rapida: Ávila-Bern-Dover, 3:00, 300 km (distinta)");

  r = g.dijkstra(a, d, Medium::kCar, Metric::kKm);
  check(r.found && names(g, r.path) == "Ávila,Bern,Dover" &&
            r.totalKm == 240,
        "carro, mas corta: Ávila-Bern-Dover, 240 km");

  r = g.dijkstra(d, a, Medium::kTrain, Metric::kKm);
  check(!r.found, "Dover -> Ávila en tren: no hay ruta");
  r = g.dijkstra(d, a, Medium::kCar, Metric::kKm);
  check(r.found && r.totalKm == 10, "Dover -> Ávila en carro: 10 km");
  r = g.dijkstra(a, g.findCity("Evora"), Medium::kCar, Metric::kKm);
  check(!r.found, "Ávila -> Évora: no existe ninguna ruta");
}

void testLoader() {
  std::cout << "\nLectura y validacion\n";
  const std::string path = "tests_tmp.csv";
  {
    std::ofstream f(path);
    f << "City A,City B,Time by train,Distance by train,Time by car,"
         "Distance by car\n"
      << "Madrid,Málaga,2:40,532,5:20,530\n"          // 2 valida
      << "Madrid,Malaga,9:00,999,9:00,999\n"          // 3 repetida
      << "Madrid,Fantasma,2:40\n"                     // 4 campos
      << ",Paris,1:00,100,1:00,100\n"                 // 5 origen vacio
      << "Roma,ROMA,1:00,100,1:00,100\n"              // 6 misma ciudad
      << "Paris,Lyon,1:75,100,,\n"                    // 7 minutos > 59
      << "Paris,Nice,,,,\n"                           // 8 sin medios
      << "Paris,Lille,1:00,-3,,\n"                    // 9 distancia
      << "Málaga,Madrid,,,5:30,531\n";                // 10 valida
  }
  Graph g;
  std::vector<Ruta> routes;
  LoadReport report = loadRoutes(path, routes, g);
  std::remove(path.c_str());
  check(report.rowsRead == 9 && report.valid == 2 &&
            report.rejected.size() == 7,
        "9 renglones: 2 validos, 7 descartados");
  bool linesOk = report.rejected.size() == 7 &&
                 report.rejected[0].line == 3 && report.rejected[6].line == 9;
  check(linesOk, "lineas reportadas con el encabezado como linea 1");
  check(g.cityCount() == 2, "solo Madrid y Málaga existen en el grafo");
  check(g.findCity("Fantasma") == -1 && g.findCity("Paris") == -1,
        "ciudades de renglones invalidos no existen");
  check(routes.size() == 2, "vector<Ruta> guarda solo los validos");
}

void runExperiment(const std::string& path) {
  std::cout << "\nExperimento B.3 con " << path << "\n";
  Graph g;
  std::vector<Ruta> routes;
  LoadReport report = loadRoutes(path, routes, g);
  if (!report.opened) {
    std::cout << "  (no se encontro el archivo; se omite el experimento)\n";
    return;
  }
  std::vector<std::string> keys;
  for (int i = 0; i < g.cityCount(); ++i) keys.push_back(g.city(i).key);
  ExperimentResult poly = runHashExperiment(keys, HashKind::kPolynomial);
  ExperimentResult first = runHashExperiment(keys, HashKind::kFirstChar);
  printExperimentTable(std::cout, poly, first);
}

}  // namespace

int main(int argc, char* argv[]) {
  testUtils();
  testHashTable();
  testHeapAndSort();
  testGraph();
  testLoader();
  std::cout << "\nResultado: " << passed << " pruebas OK, " << failed
            << " fallidas\n";
  runExperiment(argc > 1 ? argv[1] : "EuropeCities2026.csv");
  return failed == 0 ? 0 : 1;
}
