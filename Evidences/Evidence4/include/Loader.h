// Pamela Hernández Camacho
// A01771362
/*
 * Loader.h
 * Lectura y validacion del archivo CSV de conexiones y construccion del
 * grafo. Solo los renglones validos agregan ciudades y aristas.
 */
#ifndef LOADER_H
#define LOADER_H

#include <string>
#include <vector>

#include "Graph.h"

// Un renglon valido del archivo.
struct Ruta {
  int line;  // numero de linea en el archivo (encabezado = 1)
  std::string origin;
  std::string destination;
  int trainMinutes;
  int trainKm;
  int carMinutes;
  int carKm;
};

struct RejectedRow {
  int line;
  std::string reason;
};

struct LoadReport {
  bool opened = false;
  int rowsRead = 0;  // renglones de datos (sin contar el encabezado)
  int valid = 0;
  std::vector<RejectedRow> rejected;
};

// Lee el archivo, valida cada renglon, guarda los validos en routes y
// construye el grafo. O(R * L) para R renglones de longitud L, mas el
// costo de hasEdge (grado de salida) por renglon.
LoadReport loadRoutes(const std::string& path, std::vector<Ruta>& routes,
                      Graph& graph);

#endif  // LOADER_H
