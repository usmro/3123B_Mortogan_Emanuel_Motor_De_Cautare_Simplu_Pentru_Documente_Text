#include "Text.h"

#include <cctype>

namespace motor {
namespace text {

std::string minuscule(std::string s) {
    for (char& c : s) {
        unsigned char uc = static_cast<unsigned char>(c);
        // Transformam doar literele ASCII; octetii UTF-8 (>=128) raman intacti.
        if (uc < 128) {
            c = static_cast<char>(std::tolower(uc));
        }
    }
    return s;
}

std::vector<std::string> tokenizeaza(const std::string& text) {
    std::vector<std::string> rezultat;
    std::string curent;

    for (char c : text) {
        unsigned char uc = static_cast<unsigned char>(c);
        // Caracter "de cuvant": litera/cifra ASCII sau octet UTF-8 (diacritice).
        bool esteCuvant = (uc >= 128) || std::isalnum(uc);

        if (esteCuvant) {
            curent.push_back(c);
        } else if (!curent.empty()) {
            rezultat.push_back(minuscule(curent));
            curent.clear();
        }
    }
    if (!curent.empty()) {
        rezultat.push_back(minuscule(curent));
    }
    return rezultat;
}

} // namespace text
} // namespace motor
