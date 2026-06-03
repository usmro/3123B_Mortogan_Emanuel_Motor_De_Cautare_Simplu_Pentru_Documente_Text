#include "StopWords.h"

#include "Text.h"

namespace motor {

StopWords::StopWords()
    : cuvinte_{
          // Set implicit de stop-words pentru limba romana (forme uzuale,
          // cu si fara diacritice). Lista poate fi extinsa dupa nevoie.
          "si", "și", "in", "în", "de", "la", "cu", "un", "o", "a", "al",
          "ale", "ai", "este", "sunt", "era", "pe", "ca", "ce", "cea", "cel",
          "se", "sa", "să", "ne", "le", "lui", "ei", "din", "dintr", "pentru",
          "care", "dar", "iar", "nu", "da", "mai", "prin", "sau", "ori",
          "fi", "fie", "the", "and", "or", "of", "to", "in"} {}

StopWords::StopWords(std::set<std::string> cuvinte)
    : cuvinte_(std::move(cuvinte)) {}

bool StopWords::esteStopWord(const std::string& cuvant) const {
    return cuvinte_.find(text::minuscule(cuvant)) != cuvinte_.end();
}

void StopWords::adauga(const std::string& cuvant) {
    cuvinte_.insert(text::minuscule(cuvant));
}

std::size_t StopWords::dimensiune() const {
    return cuvinte_.size();
}

} // namespace motor
