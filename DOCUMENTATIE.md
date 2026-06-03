# Documentație tehnică — Motor de Căutare Simplu (Tema 3123B)

## 1. Scopul aplicației
Aplicația indexează o colecție de documente text și permite căutarea rapidă a
cuvintelor în acestea. Folosește un **index invers** (cuvânt → documentele în
care apare), suportă căutări booleene (AND/OR), elimină cuvintele de legătură
(stop-words) și înregistrează fiecare căutare prin design pattern-ul Observer.

## 2. Arhitectura și descrierea claselor

### 2.1. `Document` (`include/Document.h`, `src/Document.cpp`)
Reprezintă un document din colecție.
- **Câmpuri** (private): `caleFisier_`, `continut_`.
- **Metode**: constructori (cale; cale + conținut), `incarcaDinFisier()`,
  `getCale()`, `getContinut()`, `numeFisier()`.
- Moștenește `Subiect` → este **observabil**: la încărcare notifică
  observatorii cu un eveniment `IncarcareDocument`.

### 2.2. `Index` (`include/Index.h`, `src/Index.cpp`)
Indexul invers al colecției.
- **Câmp** (privat): `tabel_` de tip `std::map<std::string, std::set<size_t>>`
  (cuvânt → mulțimea de id-uri ale documentelor).
- **Metode**: `adaugaCuvant()`, `cauta()`, `contineCuvant()`,
  `numarCuvinte()`, `goleste()`, `date()`.
- Documentele sunt identificate prin indici (`size_t`) în vectorul deținut de
  `SearchEngine`, pentru a evita copierea conținutului.

### 2.3. `SearchEngine` (`include/SearchEngine.h`, `src/SearchEngine.cpp`)
Clasa-coordonator (fațadă) care leagă toate componentele.
- **Compunere**: deține `std::vector<Document>`, un `Index` și un `StopWords`.
- Moștenește `Subiect` → notifică observatorii la **fiecare căutare**.
- **Metode**: `incarcaDirector()`, `adaugaDocument()`, `construiesteIndex()`,
  `cauta()`, `cautaAND()`, `cautaOR()`, `seteazaLogger()`.
- AND = intersecția mulțimilor de id-uri; OR = reuniunea lor.

### 2.4. Pattern-ul Observer (`include/Observer.h`)
- `Observer` — interfață abstractă cu metoda virtuală pură `actualizare()`.
- `Subiect` — clasă observabilă: `adaugaObservator()`, `stergeObservator()`,
  `notifica()` (protejată). Lista de observatori este privată.

### 2.5. Ierarhia `Logger` (`include/Logger.h`, `src/Logger.cpp`)
- `Logger : public Observer` — clasă **abstractă** de bază; implementează
  `actualizare()` (formatare cu marcă de timp) și declară metoda virtuală pură
  `scrieMesaj()`.
- `LoggerConsola : public Logger` — scrie la `std::cout`.
- `LoggerFisier : public Logger` — scrie (append) într-un fișier de log.

### 2.6. `StopWords` (`include/StopWords.h`, `src/StopWords.cpp`)
Gestionează mulțimea de stop-words (română + câteva uzuale din engleză).
Metode: `esteStopWord()`, `adauga()`, `dimensiune()`.

### 2.7. Utilitare text (`include/Text.h`, `src/Text.cpp`)
- `minuscule()` — normalizare ASCII (păstrează octeții UTF-8 ai diacriticelor).
- `tokenizeaza()` — împarte textul în cuvinte normalizate.
- `alatura()` — **template** de funcție care concatenează o colecție.

### 2.8. Excepții (`include/Exceptii.h`)
Ierarhie: `EroareMotor : std::runtime_error`, iar `EroareFisier`,
`EroareDirector`, `EroareCautare` derivă din `EroareMotor`. Codul client poate
prinde specific sau generic (`catch (const EroareMotor&)`).

### 2.9. `Consola` (`include/Consola.h`)
Modul header-only pentru interfața de consolă: culori ANSI, casete desenate cu
caractere Unicode (box-drawing) și funcții de aliniere care țin cont de UTF-8
(diacriticele ocupă o singură coloană). Culorile se activează doar dacă ieșirea
este un terminal real (`isatty`) și se pot controla prin variabilele de mediu
`NO_COLOR` (dezactivare) și `CLICOLOR_FORCE` (forțare).

## 3. Diagrame UML (simplificate)

### 3.1. Diagrama de clase (relații principale)
```
            «interface»                         «abstract»
            +Observer+                          +  Logger  +
        +----------------+                   +----------------+
        | +actualizare() |◄──────────────────| +actualizare() |
        +----------------+   (mostenire)      | #scrieMesaj()  |◄─┐
                ▲                             +----------------+  │ mostenire
                │ foloseste (notifica)                ▲           │
                │                          ┌──────────┴────────┐  │
        +----------------+                 │                   │  │
        |    Subiect     |        +----------------+   +----------------+
        +----------------+        | LoggerConsola  |   |  LoggerFisier  |
        | -observatori   |        +----------------+   +----------------+
        | +adauga/sterge |
        | #notifica()    |
        +----------------+
            ▲        ▲
   mostenire│        │ mostenire
            │        │
   +--------------+  +-------------------------------------------+
   |  Document    |  |              SearchEngine                 |
   +--------------+  +-------------------------------------------+
   | -caleFisier  |  | -documente: vector<Document>  (compunere) |
   | -continut    |  | -index: Index                 (compunere) |
   | +incarca...  |  | -stopWords: StopWords         (compunere) |
   +--------------+  | +incarcaDirector/construiesteIndex        |
                     | +cauta / cautaAND / cautaOR               |
                     +-------------------------------------------+
                                      │ foloseste
                                      ▼
                              +----------------+
                              |     Index      |
                              +----------------+
                              | -tabel: map<   |
                              |  string,       |
                              |  set<size_t>>  |
                              +----------------+
```

### 3.2. Diagrama de secvență — o căutare
```
Utilizator -> SearchEngine : cauta("mere")
SearchEngine -> Index      : cauta("mere")
Index --> SearchEngine     : {id-uri documente}
SearchEngine -> Subiect    : notifica(Eveniment Cautare)
Subiect -> Logger          : actualizare(ev)
Logger -> LoggerConsola/Fisier : scrieMesaj(...)
SearchEngine --> Utilizator: vector<const Document*>
```

## 4. Concepte POO folosite

| Concept          | Unde apare |
|------------------|-----------|
| **Încapsulare**  | Toate câmpurile sunt `private`, accesul se face prin metode. |
| **Moștenire**    | `Document`/`SearchEngine : Subiect`; `Logger... : Logger : Observer`; ierarhia de excepții. |
| **Polimorfism**  | Apel virtual `notifica() → actualizare() → scrieMesaj()`; observatori stocați ca `Observer*`. |
| **Abstractizare**| `Observer` și `Logger` sunt clase abstracte (metode virtuale pure). |
| **Template-uri** | Containerele STL (`map`, `set`, `vector`) + funcția template `alatura()`. |
| **Excepții**     | `EroareFisier`, `EroareDirector`, `EroareCautare`, tratate cu `try/catch`. |
| **Compunere**    | `SearchEngine` deține `Index`, `StopWords`, `vector<Document>`. |
| **Design pattern** | Observer (Subiect/Observer/Logger). |

## 5. Decizii de proiectare
- **Index pe id-uri, nu pe copii ale documentelor** — economisește memorie și
  păstrează o singură sursă de adevăr (vectorul din `SearchEngine`).
- **Normalizare la minuscule** — căutările sunt case-insensitive.
- **Tokenizare conștientă de UTF-8** — octeții ≥ 128 (diacritice) sunt tratați
  ca litere, deci cuvintele cu diacritice nu sunt rupte.
- **Doi loggeri simultan** — același eveniment poate ajunge la consolă și în
  fișier, demonstrând extensibilitatea pattern-ului Observer.

## 6. Interfața de consolă (comenzi și opțiuni)

### 6.1. Lansarea aplicației
```bash
./build/motor [director]      # director implicit: "documente"
# sau prin Makefile:
make run                      # echivalent cu ./build/motor documente
```
Argumentul opțional este directorul din care se încarcă fișierele `.txt`.

La pornire, aplicația: (1) afișează un banner, (2) încarcă documentele și
construiește indexul, (3) afișează o linie de status (număr documente / cuvinte
distincte / stop-words activ) și (4) afișează meniul de comenzi. Apoi apare
promptul interactiv `cautare ▸`.

### 6.2. Comenzile disponibile la prompt

| Comandă               | Descriere / opțiuni                                       |
|-----------------------|-----------------------------------------------------------|
| `cuvant`              | Căutare simplă: documentele care conțin acel cuvânt.      |
| `AND cuv1 cuv2 ...`   | Intersecție: documente care conțin **TOATE** cuvintele.   |
| `OR cuv1 cuv2 ...`    | Reuniune: documente care conțin **cel puțin un** cuvânt.  |
| `:lista`              | Listează documentele indexate (nume + cale).              |
| `:stats`              | Afișează statistici despre index.                         |
| `:meniu`              | Reafișează meniul de comenzi (alias: `:ajutor`).          |
| `:clear`              | Curăță ecranul și reafișează banner-ul.                   |
| `:iesire`             | Închide programul (alias: `:quit`, `:exit`).              |

Observații:
- Căutarea este *case-insensitive* (`Mere` = `mere`).
- Stop-words ("și", "în", ...) sunt ignorate la indexare, deci căutarea lor nu
  întoarce rezultate.
- Fiecare căutare este înregistrată de `Logger` la consolă (linie gri, discretă)
  și în fișierul `cautari.log`.

### 6.3. Opțiuni de culoare (variabile de mediu)
| Variabilă          | Efect                                                       |
|--------------------|-------------------------------------------------------------|
| `NO_COLOR=1`       | Dezactivează complet culorile.                              |
| `CLICOLOR_FORCE=1` | Forțează culorile chiar și când ieșirea e redirecționată.   |

Implicit, culorile sunt active doar într-un terminal real; la redirecționarea
în fișier sau prin pipe, ele se dezactivează automat (fără coduri reziduale).

## 7. Posibile îmbunătățiri
- **Ranking de relevanță** (ex: TF-IDF) în loc de potrivire binară.
- **Persistarea indexului** pe disc, pentru a evita reindexarea la fiecare rulare.
- **Căutare cu fraze exacte** și operatorul `NOT`.
- **Stemming / lematizare** pentru limba română (ex: "mere"/"măr").
- **Smart pointers** (`shared_ptr`) pentru gestiunea observatorilor, dacă
  durata lor de viață devine mai complexă.
- **Paralelizarea indexării** pentru colecții mari de documente.
- **Suport pentru alte formate** (`.md`, `.csv`) prin clase derivate din `Document`.
