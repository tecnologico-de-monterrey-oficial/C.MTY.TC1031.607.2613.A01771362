/*
 * Utils.cpp
 * Implementacion de las funciones auxiliares declaradas en Utils.h.
 */
#include "Utils.h"

namespace utils {

namespace {

// Equivalente sin acento de U+00C0 .. U+00FF (Latin-1 Supplement).
const char* const kLatin1[64] = {
    "a", "a", "a", "a", "a", "a", "ae", "c",   // C0-C7  À..Ç
    "e", "e", "e", "e", "i", "i", "i", "i",    // C8-CF  È..Ï
    "d", "n", "o", "o", "o", "o", "o", "x",    // D0-D7  Ð..×
    "o", "u", "u", "u", "u", "y", "th", "ss",  // D8-DF  Ø..ß
    "a", "a", "a", "a", "a", "a", "ae", "c",   // E0-E7  à..ç
    "e", "e", "e", "e", "i", "i", "i", "i",    // E8-EF  è..ï
    "d", "n", "o", "o", "o", "o", "o", "/",    // F0-F7  ð..÷
    "o", "u", "u", "u", "u", "y", "th", "y"    // F8-FF  ø..ÿ
};

// Equivalente sin acento de un punto de codigo. Regresa "" si no hay
// equivalente conocido (en ese caso se conservan los bytes originales).
std::string foldCodePoint(unsigned int cp) {
  if (cp < 0x80) {
    char c = static_cast<char>(cp);
    if (c >= 'A' && c <= 'Z') {
      c = static_cast<char>(c - 'A' + 'a');
    }
    return std::string(1, c);
  }
  if (cp >= 0xC0 && cp <= 0xFF) {
    return kLatin1[cp - 0xC0];
  }
  // Latin Extended-A (U+0100 .. U+017F): Ł, Ś, Ž, Č, Ő, İ, etc.
  if (cp >= 0x100 && cp <= 0x17F) {
    if (cp <= 0x105) return "a";
    if (cp <= 0x10D) return "c";
    if (cp <= 0x111) return "d";
    if (cp <= 0x11B) return "e";
    if (cp <= 0x123) return "g";
    if (cp <= 0x127) return "h";
    if (cp <= 0x131) return "i";
    if (cp <= 0x133) return "ij";
    if (cp <= 0x135) return "j";
    if (cp <= 0x138) return "k";
    if (cp <= 0x142) return "l";
    if (cp <= 0x14B) return "n";
    if (cp <= 0x151) return "o";
    if (cp <= 0x153) return "oe";
    if (cp <= 0x159) return "r";
    if (cp <= 0x161) return "s";
    if (cp <= 0x167) return "t";
    if (cp <= 0x173) return "u";
    if (cp <= 0x175) return "w";
    if (cp <= 0x178) return "y";
    if (cp <= 0x17E) return "z";
    return "s";  // U+017F ſ
  }
  // Rumano: Ș ș Ț ț (U+0218 .. U+021B).
  if (cp == 0x218 || cp == 0x219) return "s";
  if (cp == 0x21A || cp == 0x21B) return "t";
  return "";
}

bool isContinuation(unsigned char byte) { return (byte & 0xC0) == 0x80; }

}  // namespace

std::string normalize(const std::string& text) {
  std::string result;
  std::size_t i = 0;
  while (i < text.size()) {
    unsigned char b0 = static_cast<unsigned char>(text[i]);
    std::size_t len = 1;
    unsigned int cp = b0;
    if (b0 >= 0x80) {
      if ((b0 >> 5) == 0x6) {
        len = 2;
        cp = b0 & 0x1F;
      } else if ((b0 >> 4) == 0xE) {
        len = 3;
        cp = b0 & 0x0F;
      } else if ((b0 >> 3) == 0x1E) {
        len = 4;
        cp = b0 & 0x07;
      }
      bool valid = len > 1 && i + len <= text.size();
      for (std::size_t k = 1; valid && k < len; ++k) {
        unsigned char bk = static_cast<unsigned char>(text[i + k]);
        if (!isContinuation(bk)) {
          valid = false;
        } else {
          cp = (cp << 6) | (bk & 0x3F);
        }
      }
      if (!valid) {  // Byte suelto o secuencia rota: se copia tal cual.
        result += text[i];
        ++i;
        continue;
      }
    }
    std::string folded = foldCodePoint(cp);
    if (folded.empty()) {
      result.append(text, i, len);
    } else {
      result += folded;
    }
    i += len;
  }
  return result;
}

std::string trim(const std::string& text) {
  const char* blanks = " \t\r\n";
  std::size_t first = text.find_first_not_of(blanks);
  if (first == std::string::npos) {
    return "";
  }
  std::size_t last = text.find_last_not_of(blanks);
  return text.substr(first, last - first + 1);
}

std::vector<std::string> split(const std::string& line, char sep) {
  std::vector<std::string> fields;
  std::string current;
  for (char c : line) {
    if (c == sep) {
      fields.push_back(current);
      current.clear();
    } else {
      current += c;
    }
  }
  fields.push_back(current);
  return fields;
}

bool parseDuration(const std::string& text, int& minutes) {
  std::size_t colon = text.find(':');
  if (colon == std::string::npos || colon == 0 || colon > 6) {
    return false;
  }
  std::string hoursText = text.substr(0, colon);
  std::string minutesText = text.substr(colon + 1);
  if (minutesText.size() != 2) {
    return false;
  }
  for (char c : hoursText) {
    if (c < '0' || c > '9') return false;
  }
  for (char c : minutesText) {
    if (c < '0' || c > '9') return false;
  }
  int hours = std::stoi(hoursText);
  int mins = std::stoi(minutesText);
  if (mins > 59) {
    return false;
  }
  minutes = hours * 60 + mins;
  return true;
}

bool parsePositiveInt(const std::string& text, int& value) {
  if (text.empty() || text.size() > 9) {
    return false;
  }
  for (char c : text) {
    if (c < '0' || c > '9') return false;
  }
  value = std::stoi(text);
  return value > 0;
}

bool parseInt(const std::string& text, int& value) {
  std::string t = trim(text);
  std::size_t start = (!t.empty() && (t[0] == '-' || t[0] == '+')) ? 1 : 0;
  if (t.size() == start || t.size() - start > 9) {
    return false;
  }
  for (std::size_t i = start; i < t.size(); ++i) {
    if (t[i] < '0' || t[i] > '9') return false;
  }
  value = std::stoi(t);
  return true;
}

std::string formatMinutes(long long minutes) {
  long long hours = minutes / 60;
  long long mins = minutes % 60;
  return std::to_string(hours) + ":" + (mins < 10 ? "0" : "") +
         std::to_string(mins);
}

std::size_t displayWidth(const std::string& text) {
  std::size_t width = 0;
  for (char c : text) {
    if (!isContinuation(static_cast<unsigned char>(c))) {
      ++width;
    }
  }
  return width;
}

std::string padRight(const std::string& text, std::size_t width) {
  std::size_t current = displayWidth(text);
  return current >= width ? text : text + std::string(width - current, ' ');
}

std::string padLeft(const std::string& text, std::size_t width) {
  std::size_t current = displayWidth(text);
  return current >= width ? text : std::string(width - current, ' ') + text;
}

}  // namespace utils