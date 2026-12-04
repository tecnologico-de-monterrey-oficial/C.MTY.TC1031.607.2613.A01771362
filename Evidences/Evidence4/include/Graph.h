// Pamela Hernández
// A01771362
/*
 * Graph.h
 * Grafo dirigido y ponderado con lista de adyacencias. Cada vertice es una
 * ciudad; cada arista guarda, para tren y para carro, el tiempo en minutos
 * y la distancia en km (kNone si el medio no existe).
 * Los vertices se localizan por nombre con la tabla hash propia.
 */
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

#include "HashTable.h"

enum class Medium { kTrain, kCar };
enum class Metric { kKm, kMinutes };

struct Edge {
  static constexpr int kNone = -1;
  int to;
  int trainMinutes;
  int trainKm;
  int carMinutes;
  int carKm;

  bool hasTrain() const { return trainKm != kNone; }
  bool hasCar() const { return carKm != kNone; }
};

struct City {
  std::string name;  // nombre original, para mostrar
  std::string key;   // nombre normalizado, clave de la tabla hash
};

struct DijkstraStats {
  long long pushes = 0;
  long long pops = 0;
  long long discarded = 0;    // pops de entradas obsoletas (perezosa)
  long long relaxations = 0;  // aristas que mejoraron una distancia
};

struct PathResult {
  bool found = false;
  std::vector<int> path;  // indices de vertices, de origen a destino
  long long totalKm = 0;
  long long totalMinutes = 0;
  int legs = 0;  // numero de tramos (aristas)
  DijkstraStats stats;
};

class Graph {
 public:
  Graph();

  // Agrega la ciudad si no existe y regresa su indice. Promedio O(L).
  int addCity(const std::string& name);

  // Busca una ciudad por nombre tal como lo escribe el usuario (acepta
  // mayusculas y nombres sin acento). Regresa -1 si no existe.
  int findCity(const std::string& name) const;
  int findCity(const std::string& name, int& comparisons) const;

  // Agrega la arista dirigida from -> to. O(1).
  void addEdge(int from, const Edge& edge);

  // true si ya existe la arista from -> to. O(grado de salida de from).
  bool hasEdge(int from, int to) const;

  // Ordena alfabeticamente los vecinos de cada vertice (Merge Sort).
  // O(E log d). Se llama una vez despues de cargar.
  void sortNeighbors();

  // Indices de las ciudades en orden alfabetico (normalizado y, en empate,
  // original). Regresa en comparisons las comparaciones del Merge Sort.
  std::vector<int> citiesSorted(long long& comparisons) const;

  // true si a va antes que b alfabeticamente.
  bool cityLess(int a, int b) const;

  // BFS desde start. order: orden de visita; level[v] = nivel o -1.
  // O(V + E).
  void bfs(int start, std::vector<int>& order, std::vector<int>& level) const;

  // DFS recursivo en preorden desde start. O(V + E).
  void dfs(int start, std::vector<int>& order) const;

  // Dijkstra con min-heap propio y eliminacion perezosa.
  // O((V + E) log E).
  PathResult dijkstra(int source, int target, Medium medium,
                      Metric metric) const;

  int cityCount() const { return static_cast<int>(cities_.size()); }
  int edgeCount() const { return edgeCount_; }
  const City& city(int index) const { return cities_[index]; }
  const std::vector<Edge>& neighbors(int index) const { return adj_[index]; }
  HashStats hashStats() const { return index_.stats(); }

 private:
  void dfsVisit(int vertex, std::vector<bool>& visited,
                std::vector<int>& order) const;

  std::vector<City> cities_;
  std::vector<std::vector<Edge>> adj_;
  HashTable index_;
  int edgeCount_;
};

#endif  // GRAPH_H
