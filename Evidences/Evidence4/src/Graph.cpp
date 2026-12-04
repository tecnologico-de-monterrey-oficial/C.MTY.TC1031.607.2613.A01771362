/*
 * Graph.cpp
 * Implementacion del grafo: busqueda por nombre, BFS, DFS y Dijkstra.
 */
#include "Graph.h"

#include <climits>
#include <queue>

#include "MergeSort.h"
#include "MinHeap.h"
#include "Utils.h"

namespace {

// Entrada del heap de Dijkstra: distancia tentativa y vertice. En empate
// de distancia gana el indice menor para que el resultado sea determinista.
struct HeapItem {
  long long distance;
  int vertex;
  bool operator<(const HeapItem& other) const {
    if (distance != other.distance) {
      return distance < other.distance;
    }
    return vertex < other.vertex;
  }
};

const long long kInfinity = LLONG_MAX;

// Peso de la arista segun medio y metrica; -1 si el medio no existe.
long long edgeWeight(const Edge& edge, Medium medium, Metric metric) {
  if (medium == Medium::kTrain) {
    if (!edge.hasTrain()) return -1;
    return metric == Metric::kKm ? edge.trainKm : edge.trainMinutes;
  }
  if (!edge.hasCar()) return -1;
  return metric == Metric::kKm ? edge.carKm : edge.carMinutes;
}

}  // namespace

Graph::Graph() : index_(HashKind::kPolynomial), edgeCount_(0) {}

int Graph::addCity(const std::string& name) {
  std::string key = utils::normalize(utils::trim(name));
  int comparisons = 0;
  int existing = index_.search(key, comparisons);
  if (existing != -1) {
    return existing;
  }
  int id = static_cast<int>(cities_.size());
  cities_.push_back({utils::trim(name), key});
  adj_.emplace_back();
  index_.insert(key, id);
  return id;
}

int Graph::findCity(const std::string& name) const {
  int comparisons = 0;
  return findCity(name, comparisons);
}

int Graph::findCity(const std::string& name, int& comparisons) const {
  return index_.search(utils::normalize(utils::trim(name)), comparisons);
}

void Graph::addEdge(int from, const Edge& edge) {
  adj_[from].push_back(edge);
  ++edgeCount_;
}

bool Graph::hasEdge(int from, int to) const {
  for (const Edge& edge : adj_[from]) {
    if (edge.to == to) {
      return true;
    }
  }
  return false;
}

bool Graph::cityLess(int a, int b) const {
  const City& ca = cities_[a];
  const City& cb = cities_[b];
  if (ca.key != cb.key) {
    return ca.key < cb.key;
  }
  return ca.name < cb.name;
}

void Graph::sortNeighbors() {
  for (std::vector<Edge>& list : adj_) {
    sorting::mergeSort(list, [this](const Edge& a, const Edge& b) {
      return cityLess(a.to, b.to);
    });
  }
}

std::vector<int> Graph::citiesSorted(long long& comparisons) const {
  std::vector<int> order(cities_.size());
  for (std::size_t i = 0; i < order.size(); ++i) {
    order[i] = static_cast<int>(i);
  }
  comparisons = sorting::mergeSort(
      order, [this](int a, int b) { return cityLess(a, b); });
  return order;
}

void Graph::bfs(int start, std::vector<int>& order,
                std::vector<int>& level) const {
  order.clear();
  level.assign(cities_.size(), -1);
  std::queue<int> pending;
  level[start] = 0;
  pending.push(start);
  while (!pending.empty()) {
    int current = pending.front();
    pending.pop();
    order.push_back(current);
    // Los vecinos ya estan en orden alfabetico (sortNeighbors). Se marca
    // como visitado al encolar para no encolar dos veces la misma ciudad.
    for (const Edge& edge : adj_[current]) {
      if ((edge.hasTrain() || edge.hasCar()) && level[edge.to] == -1) {
        level[edge.to] = level[current] + 1;
        pending.push(edge.to);
      }
    }
  }
}

void Graph::dfs(int start, std::vector<int>& order) const {
  order.clear();
  std::vector<bool> visited(cities_.size(), false);
  dfsVisit(start, visited, order);
}

void Graph::dfsVisit(int vertex, std::vector<bool>& visited,
                     std::vector<int>& order) const {
  visited[vertex] = true;
  order.push_back(vertex);  // preorden: se registra al entrar
  for (const Edge& edge : adj_[vertex]) {
    if ((edge.hasTrain() || edge.hasCar()) && !visited[edge.to]) {
      dfsVisit(edge.to, visited, order);
    }
  }
}

PathResult Graph::dijkstra(int source, int target, Medium medium,
                           Metric metric) const {
  PathResult result;
  int n = cityCount();
  std::vector<long long> dist(n, kInfinity);
  std::vector<int> parent(n, -1);
  std::vector<bool> done(n, false);
  MinHeap<HeapItem> heap;

  dist[source] = 0;
  heap.push({0, source});
  ++result.stats.pushes;

  while (!heap.empty()) {
    HeapItem item = heap.pop();
    ++result.stats.pops;
    // Eliminacion perezosa: si el vertice ya se finalizo con una distancia
    // menor, esta entrada es obsoleta y se descarta. Un vertice se marca
    // como finalizado al SACARLO del heap, no al meterlo.
    if (done[item.vertex] || item.distance > dist[item.vertex]) {
      ++result.stats.discarded;
      continue;
    }
    done[item.vertex] = true;
    if (item.vertex == target) {
      break;  // la distancia al destino ya es definitiva
    }
    for (const Edge& edge : adj_[item.vertex]) {
      long long weight = edgeWeight(edge, medium, metric);
      if (weight < 0 || done[edge.to]) {
        continue;
      }
      long long candidate = dist[item.vertex] + weight;
      if (candidate < dist[edge.to]) {
        dist[edge.to] = candidate;
        parent[edge.to] = item.vertex;
        heap.push({candidate, edge.to});
        ++result.stats.pushes;
        ++result.stats.relaxations;
      }
    }
  }

  if (dist[target] == kInfinity) {
    return result;
  }

  // Reconstruye la ruta de destino a origen y la invierte.
  std::vector<int> reversed;
  for (int v = target; v != -1; v = parent[v]) {
    reversed.push_back(v);
  }
  for (std::size_t i = reversed.size(); i > 0; --i) {
    result.path.push_back(reversed[i - 1]);
  }

  // Suma km y minutos del medio elegido a lo largo de la ruta.
  for (std::size_t i = 0; i + 1 < result.path.size(); ++i) {
    for (const Edge& edge : adj_[result.path[i]]) {
      if (edge.to == result.path[i + 1]) {
        result.totalKm += edgeWeight(edge, medium, Metric::kKm);
        result.totalMinutes += edgeWeight(edge, medium, Metric::kMinutes);
        break;
      }
    }
  }
  result.legs = static_cast<int>(result.path.size()) - 1;
  result.found = true;
  return result;
}