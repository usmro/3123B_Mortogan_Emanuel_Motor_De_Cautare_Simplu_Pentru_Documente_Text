#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <string>
#include "Observer.h"

// ---------------------------------------------------------------------------
// Ierarhia de Logger-e. Un Logger este un OBSERVER care inregistreaza
// evenimentele primite (in special cautarile - cerinta facultativa Observer).
//
//   Logger          : clasa abstracta de baza (este un Observer).
//   LoggerConsola   : scrie mesajele la consola (std::cout).
//   LoggerFisier    : scrie mesajele intr-un fisier de log.
//
// Concepte POO: MOSTENIRE (LoggerConsola/LoggerFisier : Logger : Observer),
// POLIMORFISM (actualizare() apeleaza virtual scrieMesaj()), ABSTRACTIZARE.
// ---------------------------------------------------------------------------

namespace motor {

// Clasa de baza abstracta: implementeaza logica comuna (formatarea mesajului
// cu marca de timp) si lasa scrierea efectiva pe seama claselor derivate.
class Logger : public Observer {
public:
    ~Logger() override = default;

    // Implementarea interfetei Observer: formateaza si deleaga scrierea.
    void actualizare(const Eveniment& ev) override;

protected:
    // Metoda virtuala pura: fiecare logger concret decide UNDE scrie mesajul.
    virtual void scrieMesaj(const std::string& mesaj) = 0;

    // Construieste un prefix cu data/ora curenta.
    static std::string marcaTimp();
};

// Logger care scrie la consola.
class LoggerConsola : public Logger {
protected:
    void scrieMesaj(const std::string& mesaj) override;
};

// Logger care scrie intr-un fisier (modul append).
class LoggerFisier : public Logger {
public:
    // Arunca EroareFisier daca fisierul de log nu poate fi deschis.
    explicit LoggerFisier(const std::string& caleFisier);

protected:
    void scrieMesaj(const std::string& mesaj) override;

private:
    std::ofstream fisier_;
};

} // namespace motor

#endif // LOGGER_H
