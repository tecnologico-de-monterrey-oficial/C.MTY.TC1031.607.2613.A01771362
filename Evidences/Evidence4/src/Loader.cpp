/*
 * Loader.cpp
 * Implementacion de la lectura y validacion del CSV.
 */
#include "Loader.h"

#include <fstream>

#include "Utils.h"

namespace {

// Valida los dos campos (tiempo, distancia) de un medio.
// exists = false si ambos vienen vacios. Regresa "" si son validos o el
// motivo del error.
std::string parseMedium(const std::string& label, const std::string& timeText,
                        const std::string& kmText, bool& exists, int& minutes,
                        int& km) {
  exists = false;
  minutes = Edge::kNone;
  km = Edge::kNone;
  if (timeText.empty() && kmText.empty()) {
    return "";
  }
  if (!utils::parseDuration(timeText, minutes)) {
    return "tiempo en " + label + " invalido (\"" + timeText +
           "\"), se esperaba h:mm con minutos de 00 a 59";
  }
  if (!utils::parsePositiveInt(kmText, km)) {
    return "distancia en " + label + " invalida (\"" + kmText +
           "\"), se esperaba un entero positivo";
  }
  exists = true;
  return "";
}

}  // namespace

LoadReport loadRoutes(const std::string& path, std::vector<Ruta>& routes,
                      Graph& graph) {
  LoadReport report;
  std::ifstream file(path);
  if (!file.is_open()) {
    return report;
  }
  report.opened = true;

  std::string rawLine;
  int lineNumber = 0;
  while (std::getline(file, rawLine)) {
    ++lineNumber;
    if (lineNumber == 1) {
      continue;  // encabezado
    }
    std::string line = utils::trim(rawLine);
    ++report.rowsRead;
    if (line.empty()) {
      report.rejected.push_back({lineNumber, "renglon vacio"});
      continue;
    }

    std::vector<std::string> fields = utils::split(line, ',');
    if (fields.size() != 6) {
      report.rejected.push_back(
          {lineNumber, "tiene " + std::to_string(fields.size()) +
                           " campos (se esperaban 6)"});
      continue;
    }
    for (std::string& field : fields) {
      field = utils::trim(field);
    }

    const std::string& origin = fields[0];
    const std::string& destination = fields[1];
    if (origin.empty()) {
      report.rejected.push_back({lineNumber, "ciudad de origen vacia"});
      continue;
    }
    if (destination.empty()) {
      report.rejected.push_back({lineNumber, "ciudad de destino vacia"});
      continue;
    }
    if (utils::normalize(origin) == utils::normalize(destination)) {
      report.rejected.push_back(
          {lineNumber, "origen y destino son la misma ciudad (" + origin +
                           ")"});
      continue;
    }

    bool hasTrain = false;
    bool hasCar = false;
    Ruta ruta{lineNumber, origin, destination, 0, 0, 0, 0};
    std::string error = parseMedium("tren", fields[2], fields[3], hasTrain,
                                    ruta.trainMinutes, ruta.trainKm);
    if (error.empty()) {
      error = parseMedium("carro", fields[4], fields[5], hasCar,
                          ruta.carMinutes, ruta.carKm);
    }
    if (!error.empty()) {
      report.rejected.push_back({lineNumber, error});
      continue;
    }
    if (!hasTrain && !hasCar) {
      report.rejected.push_back(
          {lineNumber, "no trae datos de tren ni de carro"});
      continue;
    }

    // Conexion repetida: solo puede existir si ambas ciudades ya estan en
    // el grafo (es decir, aparecieron antes en renglones validos).
    int from = graph.findCity(origin);
    int to = graph.findCity(destination);
    if (from != -1 && to != -1 && graph.hasEdge(from, to)) {
      report.rejected.push_back(
          {lineNumber, "conexion repetida " + origin + " -> " + destination +
                           " (se conserva la primera)"});
      continue;
    }

    from = graph.addCity(origin);
    to = graph.addCity(destination);
    graph.addEdge(from, {to, ruta.trainMinutes, ruta.trainKm,
                         ruta.carMinutes, ruta.carKm});
    routes.push_back(ruta);
    ++report.valid;
  }

  graph.sortNeighbors();
  return report;
}
