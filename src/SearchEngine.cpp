#include "SearchEngine.h"

#include <algorithm>
#include <filesystem>
#include <set>
#include <string>

#include "Exceptii.h"
#include "Text.h"

namespace fs = std::filesystem;

namespace motor {

SearchEngine::SearchEngine(bool eliminaStopWords)
    : eliminaStopWords_(eliminaStopWords) {}

void SearchEngine::incarcaDirector(const std::string& caleDirector) {
    std::error_code ec;
    if (!fs::exists(caleDirector, ec) || !fs::is_directory(caleDirector, ec)) {
        throw EroareDirector("'" + caleDirector + "' nu este un director valid");
    }

    // Colectam mai intai caile, apoi rezervam spatiu pentru a evita
    // realocarea vectorului (mentine valide eventualele referinte).
    std::vector<std::string> cai;
    for (const auto& intrare : fs::directory_iterator(caleDirector, ec)) {
        if (intrare.is_regular_file() && intrare.path().extension() == ".txt") {
            cai.push_back(intrare.path().string());
        }
    }
    std::sort(cai.begin(), cai.end()); // ordine determinista

    documente_.reserve(documente_.size() + cai.size());
    for (const std::string& cale : cai) {
        documente_.emplace_back(cale);
        if (logger_ != nullptr) {
            documente_.back().adaugaObservator(logger_);
        }
        documente_.back().incarcaDinFisier(); // notifica IncarcareDocument
    }
}

void SearchEngine::adaugaDocument(const Document& doc) {
    documente_.push_back(doc);
    if (logger_ != nullptr) {
        documente_.back().adaugaObservator(logger_);
    }
}

void SearchEngine::construiesteIndex() {
    index_.goleste();
    for (std::size_t id = 0; id < documente_.size(); ++id) {
        const std::vector<std::string> cuvinte =
            text::tokenizeaza(documente_[id].getContinut());
        for (const std::string& cuvant : cuvinte) {
            if (eliminaStopWords_ && stopWords_.esteStopWord(cuvant)) {
                continue; // eliminarea stop-words inainte de indexare
            }
            index_.adaugaCuvant(cuvant, id);
        }
    }
}

std::vector<const Document*>
SearchEngine::idsLaDocumente(const std::set<std::size_t>& ids) const {
    std::vector<const Document*> rezultat;
    rezultat.reserve(ids.size());
    for (std::size_t id : ids) {
        if (id < documente_.size()) {
            rezultat.push_back(&documente_[id]);
        }
    }
    return rezultat;
}

std::vector<const Document*> SearchEngine::cauta(const std::string& cuvant) {
    std::set<std::size_t> ids = index_.cauta(cuvant);
    std::vector<const Document*> rezultat = idsLaDocumente(ids);

    // Motorul este OBSERVABIL: notificam fiecare cautare.
    notifica(Eveniment{TipEveniment::Cautare,
                       "termen='" + cuvant + "' -> " +
                           std::to_string(rezultat.size()) + " document(e)"});
    return rezultat;
}

std::vector<const Document*>
SearchEngine::cautaAND(const std::vector<std::string>& cuvinte) {
    if (cuvinte.empty()) {
        throw EroareCautare("cautarea AND necesita cel putin un cuvant");
    }

    // Intersectia multimilor de documente pentru fiecare cuvant.
    std::set<std::size_t> acumulator = index_.cauta(cuvinte.front());
    for (std::size_t i = 1; i < cuvinte.size() && !acumulator.empty(); ++i) {
        std::set<std::size_t> curent = index_.cauta(cuvinte[i]);
        std::set<std::size_t> temp;
        std::set_intersection(acumulator.begin(), acumulator.end(),
                              curent.begin(), curent.end(),
                              std::inserter(temp, temp.begin()));
        acumulator = std::move(temp);
    }

    std::vector<const Document*> rezultat = idsLaDocumente(acumulator);
    notifica(Eveniment{TipEveniment::Cautare,
                       "AND[" + text::alatura(cuvinte, ", ") + "] -> " +
                           std::to_string(rezultat.size()) + " document(e)"});
    return rezultat;
}

std::vector<const Document*>
SearchEngine::cautaOR(const std::vector<std::string>& cuvinte) {
    if (cuvinte.empty()) {
        throw EroareCautare("cautarea OR necesita cel putin un cuvant");
    }

    // Reuniunea multimilor de documente pentru toate cuvintele.
    std::set<std::size_t> reuniune;
    for (const std::string& cuvant : cuvinte) {
        std::set<std::size_t> curent = index_.cauta(cuvant);
        reuniune.insert(curent.begin(), curent.end());
    }

    std::vector<const Document*> rezultat = idsLaDocumente(reuniune);
    notifica(Eveniment{TipEveniment::Cautare,
                       "OR[" + text::alatura(cuvinte, ", ") + "] -> " +
                           std::to_string(rezultat.size()) + " document(e)"});
    return rezultat;
}

void SearchEngine::seteazaLogger(Observer* logger) {
    logger_ = logger;
    adaugaObservator(logger);            // logheaza cautarile (motor observabil)
    for (Document& doc : documente_) {
        doc.adaugaObservator(logger);    // logheaza incarcarile (document observabil)
    }
}

} // namespace motor
