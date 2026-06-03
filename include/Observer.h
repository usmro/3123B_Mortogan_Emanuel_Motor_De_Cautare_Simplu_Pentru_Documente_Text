#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <vector>
#include <algorithm>

// ---------------------------------------------------------------------------
// Implementarea design pattern-ului OBSERVER.
//
//   - Observer  : interfata (clasa abstracta) pentru observatori.
//   - Subiect   : clasa "observabila" care tine o lista de observatori si ii
//                 notifica atunci cand se produce un eveniment.
//
// Concepte POO ilustrate: ABSTRACTIZARE (clasa abstracta cu metoda virtuala
// pura), POLIMORFISM (apelul virtual notifica()->actualizare()),
// ENCAPSULARE (lista de observatori este privata).
// ---------------------------------------------------------------------------

namespace motor {

// Tipurile de evenimente despre care un Subiect isi poate notifica observatorii.
enum class TipEveniment {
    IncarcareDocument, // un document a fost incarcat de pe disc
    Cautare            // s-a efectuat o cautare in index
};

// Datele transmise la fiecare notificare.
struct Eveniment {
    TipEveniment tip;
    std::string mesaj;
};

// Interfata pentru orice observator. Clasa abstracta -> nu poate fi
// instantiata direct; trebuie derivata si implementata metoda actualizare().
class Observer {
public:
    virtual ~Observer() = default;
    virtual void actualizare(const Eveniment& ev) = 0; // metoda virtuala pura
};

// Clasa observabila. Orice clasa care vrea sa fie "observabila" o mosteneste.
class Subiect {
public:
    virtual ~Subiect() = default;

    // Inregistreaza un observator (pointer ne-detinut: Subiectul nu il elibereaza).
    void adaugaObservator(Observer* obs) {
        if (obs != nullptr) {
            observatori_.push_back(obs);
        }
    }

    // Elimina un observator din lista.
    void stergeObservator(Observer* obs) {
        observatori_.erase(
            std::remove(observatori_.begin(), observatori_.end(), obs),
            observatori_.end());
    }

    std::size_t numarObservatori() const { return observatori_.size(); }

protected:
    // Notifica toti observatorii inregistrati despre un eveniment.
    void notifica(const Eveniment& ev) const {
        for (Observer* obs : observatori_) {
            if (obs != nullptr) {
                obs->actualizare(ev);
            }
        }
    }

private:
    std::vector<Observer*> observatori_; // encapsulare: lista nu e accesibila direct
};

} // namespace motor

#endif // OBSERVER_H
