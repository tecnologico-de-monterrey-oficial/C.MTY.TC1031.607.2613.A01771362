/*
 * HashTable.cpp
 * Implementacion de la tabla hash con encadenamiento.
 */
#include "HashTable.h"

HashTable::HashTable(HashKind kind)
    : table_(kInitialSize), count_(0), rehashes_(0), kind_(kind) {}

std::size_t HashTable::hash(const std::string& key, std::size_t m) const {
  if (kind_ == HashKind::kFirstChar) {
    if (key.empty()) {
      return 0;
    }
    return static_cast<unsigned char>(key[0]) % m;
  }
  // Horner: h = (...((c0 * 31 + c1) * 31 + c2) ...) mod m, con mod en cada
  // paso para que el valor nunca se desborde.
  std::size_t h = 0;
  for (char c : key) {
    h = (h * 31 + static_cast<unsigned char>(c)) % m;
  }
  return h;
}

bool HashTable::insert(const std::string& key, int value) {
  std::list<Entry>& bucket = table_[hash(key, table_.size())];
  for (const Entry& entry : bucket) {
    if (entry.key == key) {
      return false;
    }
  }
  bucket.push_back({key, value});
  ++count_;
  double alpha = static_cast<double>(count_) / table_.size();
  if (alpha > kMaxLoad) {
    rehash();
  }
  return true;
}

int HashTable::search(const std::string& key, int& comparisons) const {
  comparisons = 0;
  const std::list<Entry>& bucket = table_[hash(key, table_.size())];
  for (const Entry& entry : bucket) {
    ++comparisons;
    if (entry.key == key) {
      return entry.value;
    }
  }
  return -1;
}

HashStats HashTable::stats() const {
  HashStats s{};
  s.m = table_.size();
  s.n = count_;
  s.alpha = static_cast<double>(count_) / table_.size();
  s.rehashes = rehashes_;
  for (const std::list<Entry>& bucket : table_) {
    if (bucket.empty()) {
      ++s.empty;
    }
    if (bucket.size() > s.longest) {
      s.longest = bucket.size();
    }
  }
  return s;
}

void HashTable::rehash() {
  std::size_t newSize = nextPrime(2 * table_.size());
  std::vector<std::list<Entry>> newTable(newSize);
  for (const std::list<Entry>& bucket : table_) {
    for (const Entry& entry : bucket) {
      newTable[hash(entry.key, newSize)].push_back(entry);
    }
  }
  table_.swap(newTable);
  ++rehashes_;
}

bool HashTable::isPrime(std::size_t number) {
  if (number < 2) return false;
  if (number % 2 == 0) return number == 2;
  for (std::size_t d = 3; d * d <= number; d += 2) {
    if (number % d == 0) return false;
  }
  return true;
}

std::size_t HashTable::nextPrime(std::size_t number) {
  while (!isPrime(number)) {
    ++number;
  }
  return number;
}