#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
#include "Observer.h"

// ---------------------------------------------------------------------------
// Clasa Document - reprezinta un document text din colectie.
//
// Cerinta obligatorie: Document(caleFisier, continut).
// Cerinta facultativa (Observer): Document este OBSERVABIL -> mosteneste
// Subiect si isi notifica observatorii (ex: Logger) cand este incarcat.
//
// Concepte POO: ENCAPSULARE (campuri private + getteri), MOSTENIRE
// (Document : public Subiect).
// ---------------------------------------------------------------------------

namespace motor {

class Document : public Subiect {
public:
    Document() = default;

    // Construieste un document doar cu calea; continutul se incarca ulterior
    // prin incarcaDinFisier().
    explicit Document(std::string caleFisier);

    // Construieste un document complet (folosit la testare / date in memorie).
    Document(std::string caleFisier, std::string continut);

    // Citeste continutul fisierului de la calea memorata.
    // Arunca EroareFisier daca fisierul nu poate fi deschis.
    // La succes, notifica observatorii cu un eveniment IncarcareDocument.
    void incarcaDinFisier();

    const std::string& getCale() const { return caleFisier_; }
    const std::string& getContinut() const { return continut_; }

    // Returneaza doar numele fisierului (fara cale), util pentru afisare.
    std::string numeFisier() const;

private:
    std::string caleFisier_; // encapsulare: acces doar prin getteri
    std::string continut_;
};

} // namespace motor

#endif // DOCUMENT_H
