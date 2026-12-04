// Pamela Hernández Camacho
// A01771362
/*
 * HashTable.h
 * Tabla hash con encadenamiento (separate chaining) que asocia el nombre
 * normalizado de una ciudad con el indice de su vertice en el grafo.
 *
 * - Funcion hash polinomial base 31 con el metodo de Horner, aplicando
 *   mod m en cada paso (o, para el experimento B.3, el codigo del primer
 *   caracter mod m).
 * - Tamano inicial m = 11. Despues de cada insercion, si alfa = n/m > 0.75
 *   se hace rehash al primer primo >= 2m.
 */
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <cstddef>
#include <list>
#include <string>
#include <vector>

enum class HashKind { kPolynomial, kFirstChar };

struct HashStats {
  std::size_t m;          // numero de casillas
  std::size_t n;          // numero de claves
  double alpha;           // factor de carga n/m
  std::size_t empty;      // casillas vacias
  std::size_t longest;    // longitud de la lista mas larga
  int rehashes;           // numero de rehashes realizados
};

class HashTable {
 public:
  static constexpr std::size_t kInitialSize = 11;
  static constexpr double kMaxLoad = 0.75;

  explicit HashTable(HashKind kind = HashKind::kPolynomial);

  // Inserta (clave, valor). Si la clave ya existe no la duplica y regresa
  // false. Promedio O(1); peor caso O(n) (todas en una lista) y O(n) cuando
  // provoca un rehash (amortizado O(1)).
  bool insert(const std::string& key, int value);

  // Busca la clave. Regresa el valor o -1 si no existe; en comparisons
  // deja el numero de comparaciones de claves realizadas.
  // Promedio O(1 + alfa); peor caso O(n).
  int search(const std::string& key, int& comparisons) const;

  // Estadisticas actuales de la tabla. O(m).
  HashStats stats() const;

  // Funcion hash usada por la tabla para un tamano m dado. O(L).
  std::size_t hash(const std::string& key, std::size_t m) const;

  std::size_t size() const { return count_; }

 private:
  struct Entry {
    std::string key;
    int value;
  };

  // Crece al primer primo >= 2m y reinserta todas las claves. O(n + m).
  void rehash();
  static bool isPrime(std::size_t number);
  static std::size_t nextPrime(std::size_t number);

  std::vector<std::list<Entry>> table_;
  std::size_t count_;
  int rehashes_;
  HashKind kind_;
};

#endif  // HASH_TABLE_H
