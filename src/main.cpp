#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Exceptii.h"
#include "Logger.h"
#include "SearchEngine.h"
#include "Text.h"

using namespace motor;

namespace {

void afiseazaAjutor() {
    std::cout <<
        "\nComenzi disponibile:\n"
        "  <cuvant>              cautare simpla\n"
        "  AND cuv1 cuv2 ...     documente care contin TOATE cuvintele\n"
        "  OR  cuv1 cuv2 ...     documente care contin CEL PUTIN UN cuvant\n"
        "  :ajutor               afiseaza acest mesaj\n"
        "  :iesire               inchide programul\n\n";
}

void afiseazaRezultate(const std::vector<const Document*>& docs) {
    if (docs.empty()) {
        std::cout << "  (niciun document gasit)\n";
        return;
    }
    std::cout << "  " << docs.size() << " document(e) gasit(e):\n";
    for (const Document* d : docs) {
        std::cout << "    - " << d->numeFisier() << "  (" << d->getCale() << ")\n";
    }
}

} // namespace

int main(int argc, char** argv) {
    // Directorul cu documente: argument 1 sau "documente" implicit.
    std::string director = (argc > 1) ? argv[1] : "documente";

    SearchEngine motor(/*eliminaStopWords=*/true);

    // Configuram doi observatori (Logger): unul la consola, unul in fisier.
    LoggerConsola logConsola;
    std::unique_ptr<LoggerFisier> logFisier;
    try {
        logFisier = std::make_unique<LoggerFisier>("cautari.log");
    } catch (const EroareFisier& e) {
        std::cerr << "Avertisment: " << e.what() << " (continui fara log in fisier)\n";
    }

    motor.seteazaLogger(&logConsola);
    if (logFisier) {
        motor.adaugaObservator(logFisier.get());
    }

    try {
        std::cout << "Incarc documentele din directorul '" << director << "'...\n";
        motor.incarcaDirector(director);
        motor.construiesteIndex();
        std::cout << "Indexare completa: "
                  << motor.getDocumente().size() << " document(e), "
                  << motor.getIndex().numarCuvinte() << " cuvant(e) distinct(e).\n";
    } catch (const EroareMotor& e) {
        std::cerr << "Eroare la initializare: " << e.what() << '\n';
        return 1;
    }

    afiseazaAjutor();

    std::string linie;
    std::cout << "> ";
    while (std::getline(std::cin, linie)) {
        std::istringstream iss(linie);
        std::string prima;
        iss >> prima;

        if (prima.empty()) {
            std::cout << "> ";
            continue;
        }

        try {
            if (prima == ":iesire" || prima == ":quit" || prima == ":exit") {
                break;
            } else if (prima == ":ajutor" || prima == ":help") {
                afiseazaAjutor();
            } else if (prima == "AND" || prima == "and") {
                std::vector<std::string> cuvinte;
                std::string c;
                while (iss >> c) cuvinte.push_back(c);
                afiseazaRezultate(motor.cautaAND(cuvinte));
            } else if (prima == "OR" || prima == "or") {
                std::vector<std::string> cuvinte;
                std::string c;
                while (iss >> c) cuvinte.push_back(c);
                afiseazaRezultate(motor.cautaOR(cuvinte));
            } else {
                afiseazaRezultate(motor.cauta(prima));
            }
        } catch (const EroareMotor& e) {
            std::cerr << "  " << e.what() << '\n';
        }
        std::cout << "> ";
    }

    std::cout << "La revedere!\n";
    return 0;
}
