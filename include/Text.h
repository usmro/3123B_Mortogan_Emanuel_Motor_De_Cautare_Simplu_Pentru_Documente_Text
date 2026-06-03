#ifndef TEXT_H
#define TEXT_H

#include <string>
#include <vector>
#include <sstream>

// ---------------------------------------------------------------------------
// Utilitare pentru manipularea stringurilor (cerinta obligatorie).
//
// Contine si un TEMPLATE de functie (alatura) pentru a ilustra programarea
// generica, pe langa folosirea intensiva a containerelor STL (template-uri).
// ---------------------------------------------------------------------------

namespace motor {
namespace text {

// Transforma literele ASCII A-Z in minuscule. Octetii multi-byte UTF-8
// (diacritice) sunt lasati neschimbati, pentru a nu corupe codarea.
std::string minuscule(std::string s);

// Imparte un text in cuvinte ("token-uri"). Un caracter face parte dintr-un
// cuvant daca este litera/cifra ASCII sau octet UTF-8 (>=128, ex: diacritice).
// Restul (spatii, punctuatie) sunt separatori. Rezultatul este normalizat
// la minuscule.
std::vector<std::string> tokenizeaza(const std::string& text);

// TEMPLATE: concateneaza elementele unei colectii (orice container iterabil)
// intr-un singur string, folosind separatorul dat. Demonstreaza programarea
// generica peste tipuri arbitrare de containere si elemente.
template <typename Colectie>
std::string alatura(const Colectie& elemente, const std::string& separator) {
    std::ostringstream oss;
    bool primul = true;
    for (const auto& el : elemente) {
        if (!primul) {
            oss << separator;
        }
        oss << el;
        primul = false;
    }
    return oss.str();
}

} // namespace text
} // namespace motor

#endif // TEXT_H
