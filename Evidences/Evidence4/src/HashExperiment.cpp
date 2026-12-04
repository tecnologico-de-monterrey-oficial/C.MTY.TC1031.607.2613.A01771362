/*
 * HashExperiment.cpp
 * Implementacion del experimento B.3 y de la impresion de estadisticas.
 */
#include "HashExperiment.h"

#include <iomanip>

#include "Utils.h"

ExperimentResult runHashExperiment(const std::vector<std::string>& keys,
                                   HashKind kind) {
  HashTable table(kind);
  for (std::size_t i = 0; i < keys.size(); ++i) {
    table.insert(keys[i], static_cast<int>(i));
  }
  long long total = 0;
  for (const std::string& key : keys) {
    int comparisons = 0;
    table.search(key, comparisons);
    total += comparisons;
  }
  ExperimentResult result;
  result.stats = table.stats();
  result.averageComparisons =
      keys.empty() ? 0.0 : static_cast<double>(total) / keys.size();
  return result;
}

void printHashStats(std::ostream& out, const HashStats& stats) {
  out << "Tabla hash (encadenamiento, polinomial base 31):\n"
      << "  m (casillas)        : " << stats.m << "\n"
      << "  n (ciudades)        : " << stats.n << "\n"
      << "  factor de carga a   : " << std::fixed << std::setprecision(3)
      << stats.alpha << "\n"
      << "  casillas vacias     : " << stats.empty << "\n"
      << "  lista mas larga     : " << stats.longest << "\n"
      << "  rehashes            : " << stats.rehashes << "\n";
  out.unsetf(std::ios::fixed);
}

void printExperimentTable(std::ostream& out, const ExperimentResult& poly,
                          const ExperimentResult& first) {
  const int w = 22;
  out << std::left << std::setw(34) << "Metrica" << std::right
      << std::setw(w) << "Polinomial base 31" << std::setw(w)
      << "Primer caracter" << "\n";
  out << std::string(34 + 2 * w, '-') << "\n";
  out << std::left << std::setw(34) << "m final" << std::right << std::setw(w)
      << poly.stats.m << std::setw(w) << first.stats.m << "\n";
  out << std::left << std::setw(34) << "n" << std::right << std::setw(w)
      << poly.stats.n << std::setw(w) << first.stats.n << "\n";
  out << std::fixed << std::setprecision(3);
  out << std::left << std::setw(34) << "factor de carga" << std::right
      << std::setw(w) << poly.stats.alpha << std::setw(w)
      << first.stats.alpha << "\n";
  out << std::left << std::setw(34) << "casillas vacias" << std::right
      << std::setw(w) << poly.stats.empty << std::setw(w)
      << first.stats.empty << "\n";
  out << std::left << std::setw(34) << "lista mas larga" << std::right
      << std::setw(w) << poly.stats.longest << std::setw(w)
      << first.stats.longest << "\n";
  out << std::left << std::setw(34) << "rehashes" << std::right
      << std::setw(w) << poly.stats.rehashes << std::setw(w)
      << first.stats.rehashes << "\n";
  out << std::left << std::setw(34) << "comparaciones prom. (exitosa)"
      << std::right << std::setw(w) << poly.averageComparisons
      << std::setw(w) << first.averageComparisons << "\n";
  out.unsetf(std::ios::fixed);
  out << std::left;
}