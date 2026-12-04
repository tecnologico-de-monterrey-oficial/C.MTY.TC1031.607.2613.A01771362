// Pamela Hernández Camacho
// A01771362
/*
 * Utils.h
 * Funciones auxiliares: normalizacion de nombres (minusculas y sin acentos),
 * separacion de campos CSV, validacion de tiempos h:mm y de enteros positivos,
 * y formato de minutos a h:mm.
 */
#ifndef UTILS_H
#define UTILS_H

#include <cstddef>
#include <string>
#include <vector>

namespace utils {

// Convierte un nombre UTF-8 a minusculas y sin acentos.
// "Málaga" -> "malaga", "Östersund" -> "ostersund", "Kraków" -> "krakow".
// Complejidad: O(L), L = numero de bytes del nombre.
std::string normalize(const std::string& text);

// Quita espacios, tabuladores y '\r' al inicio y al final. O(L).
std::string trim(const std::string& text);

// Separa una linea por el caracter sep, conservando campos vacios. O(L).
std::vector<std::string> split(const std::string& line, char sep);

// Convierte "h:mm" a minutos. Las horas pueden ser >= 24; los minutos van
// de 00 a 59 y deben tener exactamente dos digitos. Regresa false si el
// formato es invalido. O(L).
bool parseDuration(const std::string& text, int& minutes);

// Convierte un texto a entero positivo (> 0), solo digitos. O(L).
bool parsePositiveInt(const std::string& text, int& value);

// Convierte un texto a entero (puede ser 0 o negativo). O(L).
bool parseInt(const std::string& text, int& value);

// Convierte minutos a "h:mm". O(1).
std::string formatMinutes(long long minutes);

// Numero de caracteres visibles de un texto UTF-8 (no cuenta bytes de
// continuacion). Sirve para alinear columnas con nombres acentuados. O(L).
std::size_t displayWidth(const std::string& text);

// Rellena con espacios a la derecha hasta width caracteres visibles. O(L).
std::string padRight(const std::string& text, std::size_t width);

// Rellena con espacios a la izquierda hasta width caracteres visibles. O(L).
std::string padLeft(const std::string& text, std::size_t width);

}  // namespace utils

#endif  // UTILS_H