#ifndef STOPWORDS_H
#define STOPWORDS_H

#include <set>
#include <string>

// ---------------------------------------------------------------------------
// Clasa StopWords - gestioneaza lista de "cuvinte de oprire" (stop-words):
// cuvinte foarte frecvente, fara valoare in cautare ("si", "in", "de", ...).
// Cerinta facultativa: eliminarea stop-words inainte de indexare.
//
// Concept POO: ENCAPSULARE - multimea de cuvinte este privata, accesul se
// face doar prin metode publice.
// ---------------------------------------------------------------------------

namespace motor {

class StopWords {
public:
    // Construieste lista implicita de stop-words pentru limba romana.
    StopWords();

    // Construieste o lista personalizata de stop-words.
    explicit StopWords(std::set<std::string> cuvinte);

    // Verifica daca un cuvant este stop-word (comparatie pe forma minuscula).
    bool esteStopWord(const std::string& cuvant) const;

    // Adauga un cuvant la lista.
    void adauga(const std::string& cuvant);

    // Numarul de stop-words din lista.
    std::size_t dimensiune() const;

private:
    std::set<std::string> cuvinte_; // multime ordonata (container STL = template)
};

} // namespace motor

#endif // STOPWORDS_H
