#include "Logger.h"

#include <chrono>
#include <ctime>
#include <iostream>

#include "Consola.h"
#include "Exceptii.h"

namespace motor {

std::string Logger::marcaTimp() {
    std::time_t acum = std::time(nullptr);
    std::tm tmLocal{};
#if defined(_WIN32)
    localtime_s(&tmLocal, &acum);
#else
    localtime_r(&acum, &tmLocal);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmLocal);
    return std::string(buf);
}

void Logger::actualizare(const Eveniment& ev) {
    // Logica comuna de formatare; scrierea efectiva e delegata polimorfic.
    std::string eticheta =
        (ev.tip == TipEveniment::Cautare) ? "[CAUTARE]" : "[DOCUMENT]";
    scrieMesaj("[" + marcaTimp() + "] " + eticheta + " " + ev.mesaj);
}

// ----- LoggerConsola -------------------------------------------------------
void LoggerConsola::scrieMesaj(const std::string& mesaj) {
    // Afisare discreta (gri), ca un jurnal de sistem subtil sub rezultate.
    std::cout << consola::gri() << "  " << mesaj << consola::reset() << '\n';
}

// ----- LoggerFisier --------------------------------------------------------
LoggerFisier::LoggerFisier(const std::string& caleFisier)
    : fisier_(caleFisier, std::ios::app) {
    if (!fisier_) {
        throw EroareFisier("nu pot deschide fisierul de log '" + caleFisier + "'");
    }
}

void LoggerFisier::scrieMesaj(const std::string& mesaj) {
    fisier_ << mesaj << '\n';
    fisier_.flush();
}

} // namespace motor
