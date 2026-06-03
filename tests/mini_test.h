#ifndef MINI_TEST_H
#define MINI_TEST_H

#include <iostream>
#include <string>

// ---------------------------------------------------------------------------
// Cadru de testare minimal, fara dependinte externe (cerinta: teste unitare
// simple). Numara verificarile reusite/esuate si raporteaza la final.
// Folosire:
//   TEST("nume test") { ASSERT_TRUE(cond); ASSERT_EQ(a, b); }
//   ... la final: return mini_test::raport();
// ---------------------------------------------------------------------------

namespace mini_test {

inline int& treceri()  { static int n = 0; return n; }
inline int& esecuri()  { static int n = 0; return n; }

inline void verifica(bool conditie, const std::string& expresie,
                     const char* fisier, int linie) {
    if (conditie) {
        ++treceri();
    } else {
        ++esecuri();
        std::cerr << "  ESEC: " << expresie
                  << " (" << fisier << ":" << linie << ")\n";
    }
}

inline int raport() {
    std::cout << "\n==================================\n";
    std::cout << "Rezultat teste: " << treceri() << " trecute, "
              << esecuri() << " esuate.\n";
    std::cout << "==================================\n";
    return esecuri() == 0 ? 0 : 1;
}

} // namespace mini_test

#define ASSERT_TRUE(cond) \
    mini_test::verifica((cond), #cond, __FILE__, __LINE__)

#define ASSERT_FALSE(cond) \
    mini_test::verifica(!(cond), "!(" #cond ")", __FILE__, __LINE__)

#define ASSERT_EQ(a, b) \
    mini_test::verifica((a) == (b), #a " == " #b, __FILE__, __LINE__)

#define TEST(nume) \
    std::cout << "[ TEST ] " << (nume) << "\n";

#endif // MINI_TEST_H
