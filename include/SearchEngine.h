#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <string>
#include <vector>
#include "Document.h"
#include "Index.h"
#include "Observer.h"
#include "StopWords.h"

// ---------------------------------------------------------------------------
// Clasa SearchEngine - coordoneaza intreaga functionalitate:
//   - incarca documente dintr-un director (cerinta obligatorie);
//   - construieste indexul invers (cerinta obligatorie);
//   - cauta un cuvant si returneaza documentele relevante (obligatorie);
//   - cautare avansata AND / OR intre cuvinte (cerinta facultativa);
//   - elimina stop-words inainte de indexare (cerinta facultativa).
//
// Este OBSERVABIL (mosteneste Subiect): notifica observatorii la fiecare
// cautare, astfel incat un Logger sa poata inregistra fiecare cautare.
//
// Concepte POO: COMPUNERE (contine Index, StopWords, vector<Document>),
// MOSTENIRE (: Subiect), ENCAPSULARE.
// ---------------------------------------------------------------------------

namespace motor {

class SearchEngine : public Subiect {
public:
    // eliminaStopWords = true => cuvintele de oprire sunt ignorate la indexare.
    explicit SearchEngine(bool eliminaStopWords = true);

    // Incarca toate fisierele .txt dintr-un director.
    // Arunca EroareDirector daca directorul nu exista / nu e director.
    void incarcaDirector(const std::string& caleDirector);

    // Adauga un document deja construit (util la testare / date in memorie).
    void adaugaDocument(const Document& doc);

    // (Re)construieste indexul invers din documentele incarcate.
    void construiesteIndex();

    // Cautare simpla: returneaza documentele care contin cuvantul dat.
    std::vector<const Document*> cauta(const std::string& cuvant);

    // Cautare AND: documente care contin TOATE cuvintele.
    std::vector<const Document*> cautaAND(const std::vector<std::string>& cuvinte);

    // Cautare OR: documente care contin CEL PUTIN UNUL dintre cuvinte.
    std::vector<const Document*> cautaOR(const std::vector<std::string>& cuvinte);

    // Ataseaza un logger (observator) la motor SI la fiecare document deja
    // incarcat, astfel incat sa fie inregistrate atat cautarile cat si
    // incarcarile de documente.
    void seteazaLogger(Observer* logger);

    const std::vector<Document>& getDocumente() const { return documente_; }
    const Index& getIndex() const { return index_; }
    StopWords& getStopWords() { return stopWords_; }

private:
    // Converteste o multime de id-uri in pointeri catre documente.
    std::vector<const Document*> idsLaDocumente(const std::set<std::size_t>& ids) const;

    std::vector<Document> documente_; // compunere
    Index index_;                     // compunere
    StopWords stopWords_;             // compunere
    bool eliminaStopWords_;
    Observer* logger_ = nullptr;      // observator curent (ne-detinut)
};

} // namespace motor

#endif // SEARCHENGINE_H
