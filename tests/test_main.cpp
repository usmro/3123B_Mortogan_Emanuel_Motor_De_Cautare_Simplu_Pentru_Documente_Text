#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <vector>

#include "Document.h"
#include "Exceptii.h"
#include "Index.h"
#include "Logger.h"
#include "Observer.h"
#include "SearchEngine.h"
#include "StopWords.h"
#include "Text.h"
#include "mini_test.h"

using namespace motor;
namespace fs = std::filesystem;

// Observator de test: numara notificarile primite (pentru testarea Observer).
class ObservatorTest : public Observer {
public:
    int cautari = 0;
    int incarcari = 0;
    void actualizare(const Eveniment& ev) override {
        if (ev.tip == TipEveniment::Cautare) ++cautari;
        else ++incarcari;
    }
};

static void testTokenizare() {
    TEST("Tokenizare si normalizare la minuscule");
    auto t = text::tokenizeaza("Salut, LUME! Mere; mere.");
    ASSERT_EQ(t.size(), static_cast<std::size_t>(4));
    ASSERT_EQ(t[0], std::string("salut"));
    ASSERT_EQ(t[1], std::string("lume"));
    ASSERT_EQ(t[2], std::string("mere"));
    ASSERT_EQ(t[3], std::string("mere"));

    ASSERT_EQ(text::minuscule("AbC123"), std::string("abc123"));
}

static void testTemplateAlatura() {
    TEST("Template alatura() pentru containere");
    std::vector<std::string> v{"a", "b", "c"};
    ASSERT_EQ(text::alatura(v, ", "), std::string("a, b, c"));
    std::set<std::string> s{"x", "y"};
    ASSERT_EQ(text::alatura(s, "-"), std::string("x-y"));
}

static void testStopWords() {
    TEST("StopWords - detectie corecta");
    StopWords sw;
    ASSERT_TRUE(sw.esteStopWord("si"));
    ASSERT_TRUE(sw.esteStopWord("IN"));   // case-insensitive
    ASSERT_FALSE(sw.esteStopWord("masina"));
    std::size_t n = sw.dimensiune();
    sw.adauga("nou");
    ASSERT_TRUE(sw.esteStopWord("nou"));
    ASSERT_EQ(sw.dimensiune(), n + 1);
}

static void testIndex() {
    TEST("Index - adaugare si cautare");
    Index idx;
    idx.adaugaCuvant("mere", 0);
    idx.adaugaCuvant("mere", 2);
    idx.adaugaCuvant("pere", 1);
    ASSERT_EQ(idx.numarCuvinte(), static_cast<std::size_t>(2));
    ASSERT_TRUE(idx.contineCuvant("MERE")); // case-insensitive
    ASSERT_EQ(idx.cauta("mere"), (std::set<std::size_t>{0, 2}));
    ASSERT_TRUE(idx.cauta("inexistent").empty());
    idx.goleste();
    ASSERT_EQ(idx.numarCuvinte(), static_cast<std::size_t>(0));
}

static void testCautareSimplaSiBooleene() {
    TEST("SearchEngine - cautare simpla, AND, OR");
    SearchEngine motor(/*eliminaStopWords=*/true);
    motor.adaugaDocument(Document("d0.txt", "mere si pere in cos"));
    motor.adaugaDocument(Document("d1.txt", "mere coapte si dulci"));
    motor.adaugaDocument(Document("d2.txt", "pere verzi in livada"));
    motor.construiesteIndex();

    // "si" / "in" sunt stop-words -> nu trebuie indexate.
    ASSERT_FALSE(motor.getIndex().contineCuvant("si"));
    ASSERT_FALSE(motor.getIndex().contineCuvant("in"));

    ASSERT_EQ(motor.cauta("mere").size(), static_cast<std::size_t>(2));
    ASSERT_EQ(motor.cauta("pere").size(), static_cast<std::size_t>(2));
    ASSERT_EQ(motor.cauta("inexistent").size(), static_cast<std::size_t>(0));

    // AND: doar documentele care contin AMBELE cuvinte (d0).
    ASSERT_EQ(motor.cautaAND({"mere", "pere"}).size(), static_cast<std::size_t>(1));
    // OR: documentele care contin cel putin unul (d0, d1, d2).
    ASSERT_EQ(motor.cautaOR({"mere", "pere"}).size(), static_cast<std::size_t>(3));
}

static void testExceptii() {
    TEST("Exceptii - director si fisier invalid, cautare goala");
    SearchEngine motor;
    bool aruncat = false;
    try {
        motor.incarcaDirector("/cale/care/nu/exista_xyz");
    } catch (const EroareDirector&) {
        aruncat = true;
    }
    ASSERT_TRUE(aruncat);

    aruncat = false;
    try {
        Document d("fisier_inexistent_123.txt");
        d.incarcaDinFisier();
    } catch (const EroareFisier&) {
        aruncat = true;
    }
    ASSERT_TRUE(aruncat);

    aruncat = false;
    try {
        motor.cautaAND({}); // lista goala -> EroareCautare
    } catch (const EroareCautare&) {
        aruncat = true;
    }
    ASSERT_TRUE(aruncat);

    // Toate trebuie sa fie si EroareMotor (mostenire).
    aruncat = false;
    try {
        motor.cautaOR({});
    } catch (const EroareMotor&) {
        aruncat = true;
    }
    ASSERT_TRUE(aruncat);
}

static void testObserver() {
    TEST("Observer - Logger inregistreaza fiecare cautare");
    SearchEngine motor;
    ObservatorTest obs;
    motor.seteazaLogger(&obs);
    motor.adaugaDocument(Document("d0.txt", "alfa beta gama"));
    motor.construiesteIndex();

    ASSERT_EQ(obs.cautari, 0);
    motor.cauta("alfa");
    motor.cauta("beta");
    motor.cautaAND({"alfa", "beta"});
    motor.cautaOR({"alfa", "gama"});
    ASSERT_EQ(obs.cautari, 4); // fiecare cautare a fost notificata
}

static void testIncarcareDinDirector() {
    TEST("SearchEngine - incarcare reala din director temporar");
    fs::path dir = fs::temp_directory_path() / "motor_test_dir";
    fs::create_directories(dir);
    {
        std::ofstream(dir / "a.txt") << "vulpea sare gardul";
        std::ofstream(dir / "b.txt") << "gardul este vechi";
        std::ofstream(dir / "ignora.md") << "acest fisier nu e txt";
    }

    SearchEngine motor;
    motor.incarcaDirector(dir.string());
    motor.construiesteIndex();

    // Doar cele doua .txt trebuie incarcate (ignora .md).
    ASSERT_EQ(motor.getDocumente().size(), static_cast<std::size_t>(2));
    ASSERT_EQ(motor.cauta("gardul").size(), static_cast<std::size_t>(2));
    ASSERT_EQ(motor.cauta("vulpea").size(), static_cast<std::size_t>(1));

    fs::remove_all(dir);
}

int main() {
    testTokenizare();
    testTemplateAlatura();
    testStopWords();
    testIndex();
    testCautareSimplaSiBooleene();
    testExceptii();
    testObserver();
    testIncarcareDinDirector();
    return mini_test::raport();
}
