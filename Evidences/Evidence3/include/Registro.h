#ifndef REGISTRO_H
#define REGISTRO_H

/*
 * Registro.h
 * Estructura de un incidente de la bitacora, validaciones y orden obligatorio:
 *   1) IP numericamente menor   2) fecha anterior   3) hora anterior
 *   4) mensaje en orden alfabetico (desempate final)
 */

#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

struct Registro {
    std::string month;     // Jan ... Dec
    int day = 0;
    int year = 0;
    std::string time;      // HH:MM:SS
    std::string ip;        // texto original
    std::string message;
    // Campos derivados para comparar rapido
    std::uint32_t ipNum = 0;   // IP como entero de 32 bits
    int dateKey = 0;           // AAAAMMDD
    int timeKey = 0;           // segundos desde 00:00:00
};

// Orden obligatorio de la actividad. O(1) salvo el desempate por mensaje (O(longitud)).
inline bool operator<(const Registro& a, const Registro& b) {
    if (a.ipNum != b.ipNum) return a.ipNum < b.ipNum;
    if (a.dateKey != b.dateKey) return a.dateKey < b.dateKey;
    if (a.timeKey != b.timeKey) return a.timeKey < b.timeKey;
    return a.message < b.message;
}

// Linea de salida: "Nov 13 2024 04:46:01 10.14.14.131 SQL Injection Attempt"
inline std::string formatRegistro(const Registro& r) {
    std::ostringstream out;
    out << r.month << ' ' << std::setw(2) << std::setfill('0') << r.day << ' '
        << r.year << ' ' << r.time << ' ' << r.ip << ' ' << r.message;
    return out.str();
}

// ------------------------- Validaciones -------------------------

inline bool digitsOnly(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (c < '0' || c > '9') return false;
    return true;
}

// Regresa 1..12 o 0 si el mes no existe.
inline int monthNumber(const std::string& month) {
    static const char* names[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; ++i) if (month == names[i]) return i + 1;
    return 0;
}

inline bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

inline int daysInMonth(int m, int y) {
    static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    return days[m] + ((m == 2 && isLeap(y)) ? 1 : 0);
}

// "HH:MM:SS" con 00-23, 00-59, 00-59. Si es valida deja los segundos en 'seconds'.
inline bool parseTime(const std::string& t, int& seconds) {
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') return false;
    std::string hs = t.substr(0, 2), ms = t.substr(3, 2), ss = t.substr(6, 2);
    if (!digitsOnly(hs) || !digitsOnly(ms) || !digitsOnly(ss)) return false;
    int h = std::stoi(hs), m = std::stoi(ms), s = std::stoi(ss);
    if (h > 23 || m > 59 || s > 59) return false;
    seconds = h * 3600 + m * 60 + s;
    return true;
}

// IPv4: exactamente 4 octetos de 1 a 3 digitos con valor 0-255.
// Convierte a entero de 32 bits: a.b.c.d -> a*2^24 + b*2^16 + c*2^8 + d.
// Asi 10.14.9.200 < 10.14.100.3 (como texto seria al reves, porque '9' > '1').
inline bool parseIP(const std::string& ip, std::uint32_t& value) {
    std::uint32_t result = 0;
    int octets = 0;
    std::size_t start = 0;
    while (true) {
        std::size_t dot = ip.find('.', start);
        std::string part = ip.substr(start, dot == std::string::npos ? std::string::npos : dot - start);
        if (part.size() > 3 || !digitsOnly(part)) return false;
        int octet = std::stoi(part);
        if (octet > 255) return false;
        result = (result << 8) | static_cast<std::uint32_t>(octet);
        if (++octets > 4) return false;
        if (dot == std::string::npos) break;
        start = dot + 1;
    }
    if (octets != 4) return false;
    value = result;
    return true;
}

inline std::string ipToString(std::uint32_t v) {
    std::ostringstream out;
    out << ((v >> 24) & 255) << '.' << ((v >> 16) & 255) << '.'
        << ((v >> 8) & 255) << '.' << (v & 255);
    return out.str();
}

#endif