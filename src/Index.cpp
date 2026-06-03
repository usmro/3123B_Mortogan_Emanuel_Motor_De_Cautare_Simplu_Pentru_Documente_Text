#include "Index.h"

#include "Text.h"

namespace motor {

void Index::adaugaCuvant(const std::string& cuvant, std::size_t idDocument) {
    // Normalizam la minuscule pentru cautari case-insensitive.
    tabel_[text::minuscule(cuvant)].insert(idDocument);
}

std::set<std::size_t> Index::cauta(const std::string& cuvant) const {
    auto it = tabel_.find(text::minuscule(cuvant));
    if (it == tabel_.end()) {
        return {};
    }
    return it->second;
}

bool Index::contineCuvant(const std::string& cuvant) const {
    return tabel_.find(text::minuscule(cuvant)) != tabel_.end();
}

std::size_t Index::numarCuvinte() const {
    return tabel_.size();
}

void Index::goleste() {
    tabel_.clear();
}

} // namespace motor
