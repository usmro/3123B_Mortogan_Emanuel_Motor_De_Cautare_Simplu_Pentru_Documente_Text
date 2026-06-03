#ifndef EXCEPTII_H
#define EXCEPTII_H

#include <stdexcept>
#include <string>

// ---------------------------------------------------------------------------
// Ierarhie de exceptii personalizate pentru motorul de cautare.
//
// Demonstreaza conceptul POO de MOSTENIRE aplicat exceptiilor: toate
// exceptiile specifice aplicatiei deriva din EroareMotor, care la randul ei
// deriva din std::runtime_error. Astfel, codul client poate prinde fie o
// eroare specifica, fie generic toate erorile motorului printr-un singur
// catch (const EroareMotor&).
// ---------------------------------------------------------------------------

namespace motor {

// Clasa de baza pentru toate erorile generate de motorul de cautare.
class EroareMotor : public std::runtime_error {
public:
    explicit EroareMotor(const std::string& mesaj)
        : std::runtime_error(mesaj) {}
};

// Aruncata cand un fisier nu poate fi deschis sau citit.
class EroareFisier : public EroareMotor {
public:
    explicit EroareFisier(const std::string& mesaj)
        : EroareMotor("Eroare fisier: " + mesaj) {}
};

// Aruncata cand un director nu exista sau nu poate fi parcurs.
class EroareDirector : public EroareMotor {
public:
    explicit EroareDirector(const std::string& mesaj)
        : EroareMotor("Eroare director: " + mesaj) {}
};

// Aruncata cand o cautare primeste argumente invalide (ex: lista goala).
class EroareCautare : public EroareMotor {
public:
    explicit EroareCautare(const std::string& mesaj)
        : EroareMotor("Eroare cautare: " + mesaj) {}
};

} // namespace motor

#endif // EXCEPTII_H
