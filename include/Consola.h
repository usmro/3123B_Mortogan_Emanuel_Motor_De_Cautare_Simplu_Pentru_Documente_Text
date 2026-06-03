#ifndef CONSOLA_H
#define CONSOLA_H

#include <cstdlib>
#include <string>

#if !defined(_WIN32)
#include <unistd.h>
#endif

// ---------------------------------------------------------------------------
// Utilitare pentru o interfata de consola placuta: culori ANSI si casete
// desenate cu caractere Unicode (box-drawing). Totul este header-only
// (functii inline), ca sa poata fi folosit din mai multe fisiere fara a
// modifica build-ul.
//
// Culorile se activeaza doar daca iesirea este un terminal real (isatty) si
// variabila de mediu NO_COLOR nu este setata. Astfel, daca output-ul este
// redirectionat intr-un fisier sau printr-un pipe, nu apar coduri ciudate.
// ---------------------------------------------------------------------------

namespace consola {

// Decide o singura data daca folosim culori.
inline bool culoriActive() {
    static const bool activ = []() {
        if (std::getenv("NO_COLOR") != nullptr) {
            return false;
        }
        const char* forteaza = std::getenv("CLICOLOR_FORCE");
        if (forteaza != nullptr && std::string(forteaza) != "0") {
            return true; // forteaza culorile chiar si prin pipe/redirectare
        }
#if defined(_WIN32)
        return false; // pe Windows nu garantam ANSI
#else
        return isatty(1) != 0; // 1 = STDOUT
#endif
    }();
    return activ;
}

// Returneaza codul ANSI dat doar daca avem culori, altfel string gol.
inline std::string cod(const char* secventa) {
    return culoriActive() ? std::string(secventa) : std::string();
}

// --- Culori / stiluri (functii, ca sa respecte starea culoriActive) -------
inline std::string reset()    { return cod("\033[0m"); }
inline std::string bold()     { return cod("\033[1m"); }
inline std::string dim()      { return cod("\033[2m"); }
inline std::string rosu()     { return cod("\033[31m"); }
inline std::string verde()    { return cod("\033[32m"); }
inline std::string galben()   { return cod("\033[33m"); }
inline std::string albastru() { return cod("\033[34m"); }
inline std::string magenta()  { return cod("\033[35m"); }
inline std::string cyan()     { return cod("\033[36m"); }
inline std::string gri()      { return cod("\033[90m"); }
inline std::string verdeAprins() { return cod("\033[92m"); }
inline std::string cyanAprins()  { return cod("\033[96m"); }

// Sterge ecranul si muta cursorul sus (doar pe terminal real).
inline std::string stergeEcran() {
    return culoriActive() ? std::string("\033[2J\033[H") : std::string();
}

// --- Masurare latime tinand cont de UTF-8 ---------------------------------
// Numara "coloanele" afisate: fiecare octet care NU este continuare UTF-8
// (adica (octet & 0xC0) != 0x80) corespunde unui caracter de latime 1.
// Se apeleaza DOAR pe text simplu (fara coduri ANSI).
inline std::size_t latimeAfisare(const std::string& s) {
    std::size_t w = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) {
            ++w;
        }
    }
    return w;
}

// Repeta o secventa (posibil multi-octet, ex: "─") de n ori.
inline std::string repeta(const std::string& unitate, std::size_t n) {
    std::string r;
    r.reserve(unitate.size() * n);
    for (std::size_t i = 0; i < n; ++i) {
        r += unitate;
    }
    return r;
}

// Completeaza la dreapta cu spatii pana la latimea ceruta (in coloane).
inline std::string padDreapta(const std::string& s, std::size_t latime) {
    std::size_t w = latimeAfisare(s);
    return (w >= latime) ? s : s + std::string(latime - w, ' ');
}

// Centreaza textul intr-un camp de latimea data.
inline std::string centreaza(const std::string& s, std::size_t latime) {
    std::size_t w = latimeAfisare(s);
    if (w >= latime) {
        return s;
    }
    std::size_t total = latime - w;
    std::size_t st = total / 2;
    return std::string(st, ' ') + s + std::string(total - st, ' ');
}

// --- Casete cu colturi rotunjite ------------------------------------------
inline std::string margineSus(std::size_t latime) {
    return cyan() + "╭" + repeta("─", latime) + "╮" + reset();
}
inline std::string margineJos(std::size_t latime) {
    return cyan() + "╰" + repeta("─", latime) + "╯" + reset();
}
inline std::string separator(std::size_t latime) {
    return cyan() + "├" + repeta("─", latime) + "┤" + reset();
}

// Construieste o linie de continut intr-o caseta. `simplu` este textul fara
// culori (folosit doar pentru calculul latimii), iar `colorat` este acelasi
// text cu eventuale coduri de culoare inserate (ce se afiseaza efectiv).
inline std::string randCaseta(const std::string& simplu,
                              const std::string& colorat,
                              std::size_t latimeInterioara) {
    std::size_t w = latimeAfisare(simplu);
    std::string spatii =
        (w < latimeInterioara) ? std::string(latimeInterioara - w, ' ') : "";
    return cyan() + "│" + reset() + colorat + spatii + cyan() + "│" + reset();
}

} // namespace consola

#endif // CONSOLA_H
