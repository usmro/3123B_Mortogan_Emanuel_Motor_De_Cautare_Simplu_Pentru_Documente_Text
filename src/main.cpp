#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Consola.h"
#include "Exceptii.h"
#include "Logger.h"
#include "SearchEngine.h"
#include "Text.h"

using namespace motor;
namespace c = consola;

namespace {

// Latimea interioara a casetelor (in coloane).
constexpr std::size_t W = 60;

// Lista comenzilor: pereche (sintaxa, descriere). Sursa unica de adevar
// pentru meniu, astfel incat afisarea si documentatia sa fie consistente.
const std::vector<std::pair<std::string, std::string>> COMENZI = {
    {"cuvant",          "Cauta documentele care contin acel cuvant"},
    {"AND a b ...",     "Documente care contin TOATE cuvintele"},
    {"OR a b ...",      "Documente care contin CEL PUTIN un cuvant"},
    {":lista",          "Afiseaza documentele indexate"},
    {":stats",          "Statistici despre index"},
    {":meniu",          "Reafiseaza acest meniu"},
    {":clear",          "Curata ecranul"},
    {":iesire",         "Inchide programul"},
};

void afiseazaBanner() {
    std::cout << "\n" << c::margineSus(W) << "\n";

    std::string t1 = "MOTOR DE CAUTARE  ·  DOCUMENTE TEXT";
    std::string t2 = "Tema 3123B  —  POO in C++ (g++)";

    std::cout << c::randCaseta("", "", W) << "\n";
    std::cout << c::randCaseta(c::centreaza(t1, W),
                              c::bold() + c::cyanAprins() + c::centreaza(t1, W) + c::reset(), W)
              << "\n";
    std::cout << c::randCaseta(c::centreaza(t2, W),
                              c::dim() + c::centreaza(t2, W) + c::reset(), W)
              << "\n";
    std::cout << c::randCaseta("", "", W) << "\n";
    std::cout << c::margineJos(W) << "\n";
}

void afiseazaMeniu() {
    std::cout << "\n" << c::margineSus(W) << "\n";

    std::string titlu = " COMENZI DISPONIBILE";
    std::cout << c::randCaseta(titlu, c::bold() + titlu + c::reset(), W) << "\n";
    std::cout << c::separator(W) << "\n";

    const std::size_t latCheie = 14; // latimea coloanei cu sintaxa
    for (const auto& cmd : COMENZI) {
        std::string cheie = c::padDreapta(cmd.first, latCheie);
        std::string simplu = "  " + cheie + " " + cmd.second;
        std::string colorat = "  " + c::bold() + c::verdeAprins() + cheie + c::reset()
                            + " " + c::dim() + cmd.second + c::reset();
        std::cout << c::randCaseta(simplu, colorat, W) << "\n";
    }
    std::cout << c::margineJos(W) << "\n";
}

void afiseazaStatus(const SearchEngine& motor) {
    std::string punct = c::verde() + "●" + c::reset();
    std::cout << "  " << punct << " "
              << c::bold() << motor.getDocumente().size() << c::reset()
              << " documente   " << punct << " "
              << c::bold() << motor.getIndex().numarCuvinte() << c::reset()
              << " cuvinte distincte   " << punct
              << " stop-words: " << c::verde() << "activ" << c::reset() << "\n";
}

void afiseazaLista(const SearchEngine& motor) {
    std::cout << "\n  " << c::bold() << "Documente indexate:" << c::reset() << "\n";
    const auto& docs = motor.getDocumente();
    if (docs.empty()) {
        std::cout << "    " << c::galben() << "(niciunul)" << c::reset() << "\n";
        return;
    }
    std::size_t i = 1;
    for (const Document& d : docs) {
        std::cout << "    " << c::cyan() << i++ << "." << c::reset() << " "
                  << c::bold() << d.numeFisier() << c::reset()
                  << "  " << c::gri() << d.getCale() << c::reset() << "\n";
    }
}

void afiseazaStats(const SearchEngine& motor) {
    std::cout << "\n  " << c::bold() << "Statistici index" << c::reset() << "\n";
    std::cout << "    Documente indexate : " << c::cyanAprins()
              << motor.getDocumente().size() << c::reset() << "\n";
    std::cout << "    Cuvinte distincte  : " << c::cyanAprins()
              << motor.getIndex().numarCuvinte() << c::reset() << "\n";
}

void afiseazaRezultate(const std::vector<const Document*>& docs,
                       const std::string& descriere) {
    if (docs.empty()) {
        std::cout << "  " << c::galben() << "▸ Niciun document gasit pentru "
                  << descriere << "." << c::reset() << "\n";
        return;
    }
    std::cout << "  " << c::verdeAprins() << "▸ Rezultate pentru "
              << descriere << c::reset() << "  " << c::dim() << "("
              << docs.size() << " document" << (docs.size() == 1 ? "" : "e")
              << ")" << c::reset() << "\n";
    std::size_t i = 1;
    for (const Document* d : docs) {
        std::cout << "    " << c::cyan() << i++ << "." << c::reset() << " "
                  << c::bold() << d->numeFisier() << c::reset()
                  << "  " << c::gri() << d->getCale() << c::reset() << "\n";
    }
}

void afiseazaPrompt() {
    std::cout << "\n" << c::bold() << c::cyan() << "cautare " << c::reset()
              << c::cyan() << "▸ " << c::reset();
}

} // namespace

int main(int argc, char** argv) {
    std::string director = (argc > 1) ? argv[1] : "documente";

    SearchEngine motor(/*eliminaStopWords=*/true);

    LoggerConsola logConsola;
    std::unique_ptr<LoggerFisier> logFisier;
    try {
        logFisier = std::make_unique<LoggerFisier>("cautari.log");
    } catch (const EroareFisier& e) {
        std::cerr << c::galben() << "Avertisment: " << e.what()
                  << " (continui fara log in fisier)" << c::reset() << "\n";
    }

    motor.seteazaLogger(&logConsola);
    if (logFisier) {
        motor.adaugaObservator(logFisier.get());
    }

    std::cout << c::stergeEcran();
    afiseazaBanner();

    try {
        std::cout << "\n  " << c::dim() << "Incarc documentele din '" << director
                  << "'..." << c::reset() << "\n";
        motor.incarcaDirector(director);
        motor.construiesteIndex();
        afiseazaStatus(motor);
    } catch (const EroareMotor& e) {
        std::cerr << "\n  " << c::rosu() << "✗ Eroare la initializare: "
                  << e.what() << c::reset() << "\n";
        return 1;
    }

    afiseazaMeniu();

    std::string linie;
    afiseazaPrompt();
    while (std::getline(std::cin, linie)) {
        std::istringstream iss(linie);
        std::string prima;
        iss >> prima;

        if (prima.empty()) {
            afiseazaPrompt();
            continue;
        }

        try {
            if (prima == ":iesire" || prima == ":quit" || prima == ":exit") {
                break;
            } else if (prima == ":meniu" || prima == ":ajutor" || prima == ":help") {
                afiseazaMeniu();
            } else if (prima == ":lista") {
                afiseazaLista(motor);
            } else if (prima == ":stats") {
                afiseazaStats(motor);
            } else if (prima == ":clear") {
                std::cout << c::stergeEcran();
                afiseazaBanner();
            } else if (prima == "AND" || prima == "and") {
                std::vector<std::string> cuvinte;
                std::string w;
                while (iss >> w) cuvinte.push_back(w);
                afiseazaRezultate(motor.cautaAND(cuvinte),
                                  "AND[" + text::alatura(cuvinte, ", ") + "]");
            } else if (prima == "OR" || prima == "or") {
                std::vector<std::string> cuvinte;
                std::string w;
                while (iss >> w) cuvinte.push_back(w);
                afiseazaRezultate(motor.cautaOR(cuvinte),
                                  "OR[" + text::alatura(cuvinte, ", ") + "]");
            } else {
                afiseazaRezultate(motor.cauta(prima), "\"" + prima + "\"");
            }
        } catch (const EroareMotor& e) {
            std::cerr << "  " << c::rosu() << "✗ " << e.what() << c::reset() << "\n";
        }
        afiseazaPrompt();
    }

    std::cout << "\n  " << c::cyan() << "La revedere!" << c::reset() << "\n\n";
    return 0;
}
