#include "Document.h"

#include <fstream>
#include <sstream>
#include <utility>

#include "Exceptii.h"

namespace motor {

Document::Document(std::string caleFisier)
    : caleFisier_(std::move(caleFisier)) {}

Document::Document(std::string caleFisier, std::string continut)
    : caleFisier_(std::move(caleFisier)), continut_(std::move(continut)) {}

void Document::incarcaDinFisier() {
    std::ifstream intrare(caleFisier_, std::ios::binary);
    if (!intrare) {
        throw EroareFisier("nu pot deschide fisierul '" + caleFisier_ + "'");
    }

    std::ostringstream buffer;
    buffer << intrare.rdbuf();
    continut_ = buffer.str();

    // Document este OBSERVABIL: notificam observatorii ca a fost incarcat.
    notifica(Eveniment{TipEveniment::IncarcareDocument,
                        "Document incarcat: " + numeFisier()});
}

std::string Document::numeFisier() const {
    // Extrage partea de dupa ultimul separator de cale ('/' sau '\\').
    std::size_t poz = caleFisier_.find_last_of("/\\");
    if (poz == std::string::npos) {
        return caleFisier_;
    }
    return caleFisier_.substr(poz + 1);
}

} // namespace motor
