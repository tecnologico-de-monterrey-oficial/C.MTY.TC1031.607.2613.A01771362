#ifndef JSON_READER_H
#define JSON_READER_H

/*
 * JsonReader.h
 * Lector propio para la bitacora: aprovecha que hay UN objeto JSON por linea.
 * Soporta valores de texto (con escapes \" \\ \/ \n \t) y numeros enteros.
 * No usa std::map: los pares llave-valor se guardan en un vector pequeno.
 */

#include <cstddef>
#include <string>
#include <vector>
#include "Registro.h"

struct JsonField {
    std::string key;
    bool isString = false;
    bool isNumber = false;
    std::string text;
    long long number = 0;
};

inline void skipSpaces(const std::string& s, std::size_t& i) {
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) ++i;
}

inline bool parseJsonString(const std::string& s, std::size_t& i, std::string& out) {
    if (i >= s.size() || s[i] != '"') return false;
    ++i;
    out.clear();
    while (i < s.size()) {
        char c = s[i++];
        if (c == '"') return true;
        if (c == '\\') {
            if (i >= s.size()) return false;
            char e = s[i++];
            if (e == 'n') out += '\n';
            else if (e == 't') out += '\t';
            else out += e;              // \" \\ \/
        } else {
            out += c;
        }
    }
    return false;  // cadena sin cerrar
}

// Interpreta una linea "{ "k": v, ... }" (con o sin coma final). O(longitud de la linea)
inline bool parseJsonLine(const std::string& line, std::vector<JsonField>& fields) {
    fields.clear();
    std::size_t i = 0;
    skipSpaces(line, i);
    if (i >= line.size() || line[i] != '{') return false;
    ++i;
    skipSpaces(line, i);
    if (i < line.size() && line[i] == '}') return true;  // objeto vacio
    while (true) {
        JsonField f;
        skipSpaces(line, i);
        if (!parseJsonString(line, i, f.key)) return false;
        skipSpaces(line, i);
        if (i >= line.size() || line[i] != ':') return false;
        ++i;
        skipSpaces(line, i);
        if (i < line.size() && line[i] == '"') {
            if (!parseJsonString(line, i, f.text)) return false;
            f.isString = true;
        } else if (i < line.size() && (line[i] == '-' || (line[i] >= '0' && line[i] <= '9'))) {
            std::size_t start = i++;
            while (i < line.size() && line[i] >= '0' && line[i] <= '9') ++i;
            f.text = line.substr(start, i - start);
            if (f.text == "-") return false;
            if (f.text.size() <= 15) {      // evita desbordar stoll
                f.number = std::stoll(f.text);
                f.isNumber = true;
            }
        } else {
            // null, true, false u otro valor: se guarda como texto sin tipo valido
            std::size_t start = i;
            while (i < line.size() && line[i] != ',' && line[i] != '}') ++i;
            f.text = line.substr(start, i - start);
        }
        fields.push_back(f);
        skipSpaces(line, i);
        if (i < line.size() && line[i] == ',') { ++i; continue; }
        if (i < line.size() && line[i] == '}') return true;
        return false;
    }
}

inline const JsonField* findField(const std::vector<JsonField>& fields, const std::string& key) {
    for (std::size_t i = 0; i < fields.size(); ++i)
        if (fields[i].key == key) return &fields[i];
    return nullptr;
}

// Valida los campos y construye el Registro. Si falla, 'motivo' explica por que.
inline bool buildRegistro(const std::vector<JsonField>& fields, Registro& r, std::string& motivo) {
    const char* required[] = {"month", "day", "year", "time", "ip", "message"};
    for (const char* k : required) {
        if (!findField(fields, k)) { motivo = std::string("falta el campo '") + k + "'"; return false; }
    }
    const JsonField* month = findField(fields, "month");
    const JsonField* day = findField(fields, "day");
    const JsonField* year = findField(fields, "year");
    const JsonField* time = findField(fields, "time");
    const JsonField* ip = findField(fields, "ip");
    const JsonField* message = findField(fields, "message");

    if (!month->isString) { motivo = "'month' no es texto"; return false; }
    if (!day->isNumber) { motivo = "'day' no es numero"; return false; }
    if (!year->isNumber) { motivo = "'year' no es numero"; return false; }
    if (!time->isString) { motivo = "'time' no es texto"; return false; }
    if (!ip->isString) { motivo = "'ip' no es texto"; return false; }
    if (!message->isString) { motivo = "'message' no es texto"; return false; }

    int m = monthNumber(month->text);
    if (m == 0) { motivo = "mes inexistente: \"" + month->text + "\""; return false; }
    if (year->number < 1 || year->number > 9999) { motivo = "anio fuera de rango: " + year->text; return false; }
    int y = static_cast<int>(year->number);
    if (day->number < 1 || day->number > daysInMonth(m, y)) {
        motivo = "dia imposible: " + month->text + " " + day->text + " " + year->text;
        return false;
    }
    int seconds = 0;
    if (!parseTime(time->text, seconds)) { motivo = "hora fuera de rango: \"" + time->text + "\""; return false; }
    std::uint32_t ipNum = 0;
    if (!parseIP(ip->text, ipNum)) { motivo = "IP mal formada: \"" + ip->text + "\""; return false; }
    bool blank = true;
    for (char c : message->text) if (c != ' ' && c != '\t') blank = false;
    if (blank) { motivo = "mensaje vacio"; return false; }

    r.month = month->text;
    r.day = static_cast<int>(day->number);
    r.year = y;
    r.time = time->text;
    r.ip = ip->text;
    r.message = message->text;
    r.ipNum = ipNum;
    r.dateKey = y * 10000 + m * 100 + r.day;
    r.timeKey = seconds;
    return true;
}

#endif