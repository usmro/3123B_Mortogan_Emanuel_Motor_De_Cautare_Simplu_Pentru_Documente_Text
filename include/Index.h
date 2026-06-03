#ifndef INDEX_H
#define INDEX_H

#include <cstddef>
#include <map>
#include <set>
#include <string>

// ---------------------------------------------------------------------------
// Clasa Index - indexul invers al colectiei de documente.
//
// Cerinta obligatorie: stocheaza un map reprezentand
//     cuvant -> multimea de documente in care apare.
// Documentele sunt identificate prin indici (size_t) in vectorul de documente
// detinut de SearchEngine, pentru a evita copierea continutului.
//
// Concepte POO: ENCAPSULARE + folosirea containerelor STL (std::map, std::set
// = template-uri ale bibliotecii standard).
// ---------------------------------------------------------------------------

namespace motor {

class Index {
public:
    // Tipul intern: cuvant -> multime de id-uri de documente.
    using TabelIndex = std::map<std::string, std::set<std::size_t>>;

    // Adauga in index aparitia unui cuvant in documentul cu id-ul dat.
    void adaugaCuvant(const std::string& cuvant, std::size_t idDocument);

    // Returneaza multimea de id-uri ale documentelor care contin cuvantul.
    // Daca nu exista, returneaza o multime goala.
    std::set<std::size_t> cauta(const std::string& cuvant) const;

    // Verifica daca un cuvant exista in index.
    bool contineCuvant(const std::string& cuvant) const;

    // Numarul de cuvinte distincte indexate.
    std::size_t numarCuvinte() const;

    // Goleste complet indexul.
    void goleste();

    // Acces read-only la tabelul intern (util pentru testare / afisare).
    const TabelIndex& date() const { return tabel_; }

private:
    TabelIndex tabel_; // encapsulare
};

} // namespace motor

#endif // INDEX_H
