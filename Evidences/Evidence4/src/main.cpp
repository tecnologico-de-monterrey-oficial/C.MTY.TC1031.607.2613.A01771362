/*
 * main.cpp
 * Evidencia 4 - TC1031. Aplicacion de rutas entre ciudades de Europa.
 *
 * Uso: ./app [archivo.csv]     (por defecto EuropeCities2026.csv)
 *
 * Menu:
 *   1. Ciudades en orden alfabetico       -> output602-1.out
 *   2. Lista de adyacencias               -> output602-2.out
 *   3. Recorridos BFS y DFS               -> output602-3.out / output602-4.out
 *   4. Rutas entre dos ciudades (Dijkstra x4)
 *   5. Salir
 *   6. Experimento B.3: polinomial vs primer caracter
 */
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Graph.h"
#include "HashExperiment.h"
#include "Loader.h"
#include "MergeSort.h"
#include "Utils.h"

namespace {

// Se lanza cuando se cierra la entrada estandar (Ctrl+D / fin de archivo).
class InputClosed : public std::runtime_error {
 public:
  InputClosed() : std::runtime_error("entrada cerrada") {}
};

// ---------------------------------------------------------------------------
// Entrada
// ---------------------------------------------------------------------------

std::string readLine(const std::string& prompt) {
  std::cout << prompt << std::flush;
  std::string line;
  if (!std::getline(std::cin, line)) {
    throw InputClosed();
  }
  return utils::trim(line);
}

// Pide una ciudad hasta que exista en el grafo. label se usa en el aviso.
int askCity(const Graph& graph, const std::string& prompt,
            const std::string& label) {
  while (true) {
    std::string name = readLine(prompt);
    if (name.empty()) {
      std::cout << "  No escribiste ningun nombre. Intenta de nuevo.\n";
      continue;
    }
    int index = graph.findCity(name);
    if (index != -1) {
      return index;
    }
    std::cout << "  La ciudad de " << label << " \"" << name
              << "\" no existe en el grafo. Intenta de nuevo.\n";
  }
}

// Pide un entero en [low, high]. Regresa false si el usuario deja vacio.
bool askOptionalInt(const std::string& prompt, int low, int high, int& value) {
  while (true) {
    std::string text = readLine(prompt);
    if (text.empty()) {
      return false;
    }
    if (utils::parseInt(text, value) && value >= low && value <= high) {
      return true;
    }
    std::cout << "  Escribe un numero entre " << low << " y " << high
              << " (o Enter para omitir).\n";
  }
}

// Pide una respuesta de un conjunto cerrado (comparando sin acentos).
std::string askChoice(const std::string& prompt,
                      const std::vector<std::string>& options) {
  while (true) {
    std::string answer = utils::normalize(readLine(prompt));
    for (const std::string& option : options) {
      if (answer == option) {
        return option;
      }
    }
    std::cout << "  Respuesta no valida. Opciones:";
    for (const std::string& option : options) {
      std::cout << " " << option;
    }
    std::cout << "\n";
  }
}

// ---------------------------------------------------------------------------
// Utilidades de salida
// ---------------------------------------------------------------------------

std::string joinPath(const Graph& graph, const std::vector<int>& path) {
  std::string text;
  for (std::size_t i = 0; i < path.size(); ++i) {
    if (i > 0) text += " -> ";
    text += graph.city(path[i]).name;
  }
  return text;
}

std::string withThousands(long long value) {
  std::string digits = std::to_string(value);
  std::string result;
  int count = 0;
  for (std::size_t i = digits.size(); i > 0; --i) {
    result.insert(result.begin(), digits[i - 1]);
    if (++count % 3 == 0 && i > 1) {
      result.insert(result.begin(), ',');
    }
  }
  return result;
}

void printTitle(const std::string& title) {
  std::cout << "\n" << std::string(70, '=') << "\n " << title << "\n"
            << std::string(70, '=') << "\n";
}

// Ciudades no visitadas, en orden alfabetico, separadas por ", " ("-" si
// no hay ninguna).
std::string unreachableList(const Graph& graph,
                            const std::vector<int>& sorted,
                            const std::vector<bool>& visited) {
  std::string text;
  for (int v : sorted) {
    if (!visited[v]) {
      if (!text.empty()) text += ", ";
      text += graph.city(v).name;
    }
  }
  return text.empty() ? "-" : text;
}

// ---------------------------------------------------------------------------
// Carga
// ---------------------------------------------------------------------------

void printLoadSummary(const LoadReport& report, const Graph& graph) {
  printTitle("Carga del archivo");
  if (!report.rejected.empty()) {
    std::cout << "Renglones descartados:\n";
    for (const RejectedRow& row : report.rejected) {
      std::cout << "  Linea " << std::setw(4) << row.line << ": "
                << row.reason << "\n";
    }
    std::cout << "\n";
  }
  std::cout << "Renglones leidos      : " << report.rowsRead << "\n"
            << "Renglones validos     : " << report.valid << "\n"
            << "Renglones descartados : " << report.rejected.size() << "\n"
            << "Ciudades              : " << graph.cityCount() << "\n"
            << "Conexiones (aristas)  : " << graph.edgeCount() << "\n\n";
  printHashStats(std::cout, graph.hashStats());
}

// ---------------------------------------------------------------------------
// Opcion 1: ciudades en orden alfabetico
// ---------------------------------------------------------------------------

void optionSortedCities(const Graph& graph) {
  printTitle("1. Ciudades en orden alfabetico");
  int n = graph.cityCount();
  const std::vector<std::string> watched = {"Malaga", "Ostersund"};

  // Prediccion antes de ordenar.
  std::vector<int> watchedIndex(watched.size(), -1);
  std::vector<int> predicted(watched.size(), 0);
  std::vector<bool> hasPrediction(watched.size(), false);
  std::cout << "Prediccion (antes de ordenar). Hay " << n << " ciudades.\n";
  for (std::size_t i = 0; i < watched.size(); ++i) {
    watchedIndex[i] = graph.findCity(watched[i]);
    if (watchedIndex[i] == -1) {
      std::cout << "  " << watched[i] << " no esta en el grafo.\n";
      continue;
    }
    hasPrediction[i] = askOptionalInt(
        "  En que posicion (1-" + std::to_string(n) + ") quedara " +
            graph.city(watchedIndex[i]).name + "? (Enter para omitir): ",
        1, n, predicted[i]);
  }

  long long comparisons = 0;
  std::vector<int> sorted = graph.citiesSorted(comparisons);

  // Mismo ordenamiento pero comparando los string originales byte por byte.
  std::vector<int> byBytes(n);
  for (int i = 0; i < n; ++i) byBytes[i] = i;
  sorting::mergeSort(byBytes, [&graph](int a, int b) {
    return graph.city(a).name < graph.city(b).name;
  });

  std::ofstream file("output602-1.out");
  const int columns = 3;
  for (int i = 0; i < n; ++i) {
    file << graph.city(sorted[i]).name << "\n";
    std::cout << utils::padLeft(std::to_string(i + 1), 4) << ". "
              << utils::padRight(graph.city(sorted[i]).name, 22);
    if ((i + 1) % columns == 0 || i == n - 1) std::cout << "\n";
  }

  std::cout << "\nAlgoritmo      : Merge Sort (por nombre normalizado; en "
               "empate, por nombre original)\n"
            << "Ciudades       : " << n << "\n"
            << "Comparaciones  : " << comparisons << "\n"
            << "Archivo        : output602-1.out\n\n";

  for (std::size_t i = 0; i < watched.size(); ++i) {
    int v = watchedIndex[i];
    if (v == -1) continue;
    int posNormalized = 0;
    int posBytes = 0;
    for (int k = 0; k < n; ++k) {
      if (sorted[k] == v) posNormalized = k + 1;
      if (byBytes[k] == v) posBytes = k + 1;
    }
    std::cout << graph.city(v).name << ": posicion " << posNormalized
              << " (comparando bytes del original quedaria en "
              << posBytes << " de " << n << ")";
    if (hasPrediction[i]) {
      std::cout << " | tu prediccion: " << predicted[i]
                << (predicted[i] == posNormalized ? " (acertaste)"
                                                  : " (no coincide)");
    }
    std::cout << "\n";
  }
}

// ---------------------------------------------------------------------------
// Opcion 2: lista de adyacencias
// ---------------------------------------------------------------------------

std::string describeEdge(const Graph& graph, const Edge& edge) {
  std::string text = graph.city(edge.to).name + " (tren ";
  if (edge.hasTrain()) {
    text += utils::formatMinutes(edge.trainMinutes) + " " +
            std::to_string(edge.trainKm) + " km";
  } else {
    text += "-";
  }
  text += " | carro ";
  if (edge.hasCar()) {
    text += utils::formatMinutes(edge.carMinutes) + " " +
            std::to_string(edge.carKm) + " km";
  } else {
    text += "-";
  }
  return text + ")";
}

void optionAdjacency(const Graph& graph) {
  printTitle("2. Lista de adyacencias");
  long long comparisons = 0;
  std::vector<int> sorted = graph.citiesSorted(comparisons);
  std::ofstream file("output602-2.out");
  for (int v : sorted) {
    std::string line = graph.city(v).name + " ->";
    const std::vector<Edge>& edges = graph.neighbors(v);
    if (edges.empty()) {
      line += " -";
    }
    for (std::size_t i = 0; i < edges.size(); ++i) {
      line += (i == 0 ? " " : ", ") + describeEdge(graph, edges[i]);
    }
    std::cout << line << "\n";
    file << line << "\n";
  }
  std::cout << "\nArchivo: output602-2.out\n\n";
  printHashStats(std::cout, graph.hashStats());
}

// ---------------------------------------------------------------------------
// Opcion 3: recorridos
// ---------------------------------------------------------------------------

void writeTraversal(const std::string& fileName, const Graph& graph,
                    const std::vector<int>& order,
                    const std::vector<int>& sorted) {
  std::vector<bool> visited(graph.cityCount(), false);
  std::ofstream file(fileName);
  for (int v : order) {
    visited[v] = true;
    file << graph.city(v).name << "\n";
  }
  file << "No alcanzables: " << unreachableList(graph, sorted, visited)
       << "\n";
}

void optionTraversals(const Graph& graph) {
  printTitle("3. Recorridos del grafo (BFS y DFS)");
  int start = askCity(graph, "Ciudad de inicio: ", "inicio");

  std::vector<int> bfsOrder;
  std::vector<int> level;
  graph.bfs(start, bfsOrder, level);
  std::vector<int> dfsOrder;
  graph.dfs(start, dfsOrder);

  long long comparisons = 0;
  std::vector<int> sorted = graph.citiesSorted(comparisons);
  std::vector<bool> visited(graph.cityCount(), false);
  for (int v : bfsOrder) visited[v] = true;
  std::string unreachable = unreachableList(graph, sorted, visited);

  std::cout << "\nBFS desde " << graph.city(start).name << ":\n";
  std::cout << "   #  " << utils::padRight("Ciudad", 26) << "Nivel\n";
  for (std::size_t i = 0; i < bfsOrder.size(); ++i) {
    std::cout << utils::padLeft(std::to_string(i + 1), 4) << "  "
              << utils::padRight(graph.city(bfsOrder[i]).name, 26)
              << level[bfsOrder[i]] << "\n";
  }
  std::cout << "No alcanzables: " << unreachable << "\n";

  std::cout << "\nDFS (preorden) desde " << graph.city(start).name << ":\n";
  std::cout << "   #  Ciudad\n";
  for (std::size_t i = 0; i < dfsOrder.size(); ++i) {
    std::cout << utils::padLeft(std::to_string(i + 1), 4) << "  "
              << graph.city(dfsOrder[i]).name << "\n";
  }
  std::cout << "No alcanzables: " << unreachable << "\n";

  writeTraversal("output602-3.out", graph, bfsOrder, sorted);
  writeTraversal("output602-4.out", graph, dfsOrder, sorted);
  std::cout << "\nVisitadas: " << bfsOrder.size() << " de "
            << graph.cityCount()
            << ". Archivos: output602-3.out (BFS), output602-4.out (DFS)\n";
}

// ---------------------------------------------------------------------------
// Opcion 4: rutas entre dos ciudades
// ---------------------------------------------------------------------------

void printRoute(const Graph& graph, const std::string& title,
                const PathResult& result, const std::string& mediumName,
                int origin, int destination) {
  std::cout << "\n--- " << title << " ---\n";
  if (!result.found) {
    std::cout << "No hay ruta en " << mediumName << " de "
              << graph.city(origin).name << " a "
              << graph.city(destination).name << ".\n";
  } else {
    std::cout << "Ruta      : " << joinPath(graph, result.path) << "\n"
              << "Distancia : " << withThousands(result.totalKm) << " km\n"
              << "Tiempo    : " << utils::formatMinutes(result.totalMinutes)
              << " h\n"
              << "Tramos    : " << result.legs << "\n";
  }
  std::cout << "Dijkstra  : push " << result.stats.pushes << ", pop "
            << result.stats.pops << ", pop descartados "
            << result.stats.discarded << ", relajaciones "
            << result.stats.relaxations << "\n";
}

// Compara la ruta mas corta y la mas rapida de un medio.
// Regresa true si son diferentes.
bool compareShortestFastest(const PathResult& shortest,
                            const PathResult& fastest,
                            const std::string& mediumName) {
  if (!shortest.found || !fastest.found) {
    return false;
  }
  if (shortest.path == fastest.path) {
    std::cout << "En " << mediumName
              << ", la ruta mas corta y la mas rapida son la MISMA.\n";
    return false;
  }
  std::cout << "En " << mediumName
            << ", la ruta mas corta y la mas rapida son DIFERENTES: la mas "
               "corta ahorra "
            << withThousands(fastest.totalKm - shortest.totalKm)
            << " km, pero la mas rapida ahorra "
            << utils::formatMinutes(shortest.totalMinutes -
                                    fastest.totalMinutes)
            << " h.\n";
  return true;
}

void printSummaryRow(const std::string& label, const PathResult& r) {
  std::cout << utils::padRight(label, 24);
  if (!r.found) {
    std::cout << utils::padLeft("sin ruta", 12) << "\n";
    return;
  }
  std::cout << utils::padLeft(withThousands(r.totalKm) + " km", 12)
            << utils::padLeft(utils::formatMinutes(r.totalMinutes) + " h", 12)
            << utils::padLeft(std::to_string(r.legs), 8) << "\n";
}

void optionRoutes(const Graph& graph) {
  printTitle("4. Rutas entre dos ciudades");
  int origin = askCity(graph, "Ciudad de origen: ", "origen");
  int destination = -1;
  while (true) {
    destination = askCity(graph, "Ciudad de destino: ", "destino");
    if (destination != origin) break;
    std::cout << "  El origen y el destino son la misma ciudad ("
              << graph.city(origin).name << "). Elige otro destino.\n";
  }

  std::cout << "\nPrediccion (antes de calcular):\n";
  std::string sameGuess = askChoice(
      "  La ruta mas corta y la mas rapida seran la misma? (si/no): ",
      {"si", "no"});
  std::string fasterGuess = askChoice(
      "  Que sera mas rapido, tren o carro? (tren/carro): ",
      {"tren", "carro"});

  PathResult trainKm =
      graph.dijkstra(origin, destination, Medium::kTrain, Metric::kKm);
  PathResult trainMin =
      graph.dijkstra(origin, destination, Medium::kTrain, Metric::kMinutes);
  PathResult carKm =
      graph.dijkstra(origin, destination, Medium::kCar, Metric::kKm);
  PathResult carMin =
      graph.dijkstra(origin, destination, Medium::kCar, Metric::kMinutes);

  std::cout << "\nDe " << graph.city(origin).name << " a "
            << graph.city(destination).name << ":\n";
  printRoute(graph, "Tren - mas corta (km)", trainKm, "tren", origin,
             destination);
  printRoute(graph, "Tren - mas rapida (tiempo)", trainMin, "tren", origin,
             destination);
  printRoute(graph, "Carro - mas corta (km)", carKm, "carro", origin,
             destination);
  printRoute(graph, "Carro - mas rapida (tiempo)", carMin, "carro", origin,
             destination);

  std::cout << "\nResumen\n"
            << utils::padRight("", 24) << utils::padLeft("Distancia", 12)
            << utils::padLeft("Tiempo", 12) << utils::padLeft("Tramos", 8)
            << "\n"
            << std::string(56, '-') << "\n";
  printSummaryRow("Tren  - mas corta", trainKm);
  printSummaryRow("Tren  - mas rapida", trainMin);
  printSummaryRow("Carro - mas corta", carKm);
  printSummaryRow("Carro - mas rapida", carMin);
  std::cout << "\n";

  bool trainDiffers = compareShortestFastest(trainKm, trainMin, "tren");
  bool carDiffers = compareShortestFastest(carKm, carMin, "carro");

  // Medio mas rapido.
  std::string fasterResult;
  if (trainMin.found && carMin.found) {
    if (trainMin.totalMinutes < carMin.totalMinutes) {
      fasterResult = "tren";
    } else if (carMin.totalMinutes < trainMin.totalMinutes) {
      fasterResult = "carro";
    } else {
      fasterResult = "empate";
    }
  } else if (trainMin.found) {
    fasterResult = "tren";
  } else if (carMin.found) {
    fasterResult = "carro";
  }

  std::cout << "\nTu prediccion contra el resultado:\n";
  if (!trainMin.found && !carMin.found) {
    std::cout << "  No existe ninguna ruta entre estas ciudades, ni en tren "
                 "ni en carro.\n";
    return;
  }
  bool anyDiffers = trainDiffers || carDiffers;
  std::cout << "  Misma ruta corta y rapida: predijiste \"" << sameGuess
            << "\"; resultado: "
            << (anyDiffers ? "son diferentes en al menos un medio"
                           : "son la misma en cada medio con ruta")
            << ((sameGuess == "no") == anyDiffers ? " (acertaste)"
                                                   : " (no coincide)")
            << "\n";
  std::cout << "  Medio mas rapido: predijiste \"" << fasterGuess
            << "\"; resultado: " << fasterResult;
  if (fasterResult == "tren" || fasterResult == "carro") {
    std::cout << " ("
              << utils::formatMinutes(fasterResult == "tren"
                                          ? trainMin.totalMinutes
                                          : carMin.totalMinutes)
              << " h)";
  }
  std::cout << (fasterGuess == fasterResult ? " (acertaste)"
                                            : " (no coincide)")
            << "\n";
}

// ---------------------------------------------------------------------------
// Opcion 6: experimento B.3
// ---------------------------------------------------------------------------

void optionHashExperiment(const Graph& graph) {
  printTitle("6. Experimento B.3: importancia de la funcion hash");
  std::vector<std::string> keys;
  for (int i = 0; i < graph.cityCount(); ++i) {
    keys.push_back(graph.city(i).key);
  }
  int n = static_cast<int>(keys.size());
  int guessPoly = 0;
  int guessFirst = 0;
  std::cout << "Prediccion: longitud de la lista mas larga con " << n
            << " ciudades.\n";
  bool hasPoly =
      askOptionalInt("  Con la funcion polinomial (Enter para omitir): ", 0,
                     n, guessPoly);
  bool hasFirst = askOptionalInt(
      "  Con el primer caracter (Enter para omitir): ", 0, n, guessFirst);

  ExperimentResult poly = runHashExperiment(keys, HashKind::kPolynomial);
  ExperimentResult first = runHashExperiment(keys, HashKind::kFirstChar);
  std::cout << "\n";
  printExperimentTable(std::cout, poly, first);
  if (hasPoly) {
    std::cout << "\nPolinomial: predijiste " << guessPoly << ", resultado "
              << poly.stats.longest << "\n";
  }
  if (hasFirst) {
    std::cout << (hasPoly ? "" : "\n") << "Primer caracter: predijiste "
              << guessFirst << ", resultado " << first.stats.longest << "\n";
  }
}

// ---------------------------------------------------------------------------
// Menu
// ---------------------------------------------------------------------------

void runMenu(const Graph& graph) {
  while (true) {
    std::cout << "\n" << std::string(70, '-') << "\n"
              << "MENU\n"
              << "  1. Ciudades en orden alfabetico\n"
              << "  2. Lista de adyacencias\n"
              << "  3. Recorridos del grafo (BFS y DFS)\n"
              << "  4. Rutas entre dos ciudades\n"
              << "  5. Salir\n"
              << "  6. Experimento B.3 (funciones hash)\n";
    int option = 0;
    std::string text = readLine("Opcion: ");
    if (!utils::parseInt(text, option) || option < 1 || option > 6) {
      std::cout << "Opcion no valida: escribe un numero del 1 al 6.\n";
      continue;
    }
    switch (option) {
      case 1: optionSortedCities(graph); break;
      case 2: optionAdjacency(graph); break;
      case 3: optionTraversals(graph); break;
      case 4: optionRoutes(graph); break;
      case 5: std::cout << "Hasta luego.\n"; return;
      case 6: optionHashExperiment(graph); break;
      default: break;
    }
  }
}

}  // namespace

int main(int argc, char* argv[]) {
  std::string path = argc > 1 ? argv[1] : "EuropeCities2026.csv";
  std::vector<Ruta> routes;
  Graph graph;
  LoadReport report = loadRoutes(path, routes, graph);
  if (!report.opened) {
    std::cerr << "No se pudo abrir el archivo \"" << path << "\".\n";
    return 1;
  }
  printLoadSummary(report, graph);
  if (graph.cityCount() == 0) {
    std::cout << "El archivo no tiene renglones validos.\n";
    return 0;
  }
  try {
    runMenu(graph);
  } catch (const InputClosed&) {
    std::cout << "\nSe cerro la entrada. Fin del programa.\n";
  }
  return 0;
}