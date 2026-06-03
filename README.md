# Motor de Căutare Simplu pentru Documente Text (Tema 3123B)

Proiect de **Programare Orientată pe Obiecte (POO)** în C++. Indexează o
colecție de documente text și permite căutarea cuvintelor în acestea, cu
suport pentru căutări booleene (AND / OR), eliminarea stop-words și
înregistrarea (logging) fiecărei căutări prin pattern-ul **Observer**.

## Cuprins
- [Funcționalități](#funcționalități)
- [Cerințe de sistem](#cerințe-de-sistem)
- [Structura proiectului](#structura-proiectului)
- [Build și rulare](#build-și-rulare)
- [Folosire](#folosire)
- [Testare](#testare)
- [Git](#git)

## Funcționalități

Cerințe **obligatorii**:
- Clasa `Document` (cale fișier + conținut).
- Clasa `Index` cu index invers `cuvânt -> mulțime de documente`.
- Încărcarea documentelor `.txt` dintr-un director.
- Construirea indexului.
- Căutarea unui cuvânt și returnarea documentelor relevante.
- Citire din fișiere și manipulare de string-uri (tokenizare).

Cerințe **facultative** (toate implementate):
- **Observer**: `Document` și `SearchEngine` sunt observabile; `Logger`
  (consolă + fișier) înregistrează fiecare căutare și fiecare încărcare.
- Căutare avansată **AND** / **OR** între cuvinte.
- Eliminarea **stop-words** ("și", "în", ...) înainte de indexare.
- **Teste unitare** simple, fără biblioteci externe.

## Cerințe de sistem
- Compilator C++ cu suport **C++17** (ex: `g++` 7+ sau `clang++` 5+).
  Se folosește `std::filesystem` pentru parcurgerea directoarelor.
- `make` (recomandat) **sau** `cmake` (≥ 3.10).
- Nu sunt necesare biblioteci externe.

## Structura proiectului
```
motor-cautare/
├── include/        # Fișiere header (interfețe clase)
│   ├── Consola.h   # culori ANSI + casete pentru interfață
│   ├── Document.h
│   ├── Exceptii.h
│   ├── Index.h
│   ├── Logger.h
│   ├── Observer.h
│   ├── SearchEngine.h
│   ├── StopWords.h
│   └── Text.h
├── src/            # Implementări (.cpp)
│   ├── Document.cpp
│   ├── Index.cpp
│   ├── Logger.cpp
│   ├── SearchEngine.cpp
│   ├── StopWords.cpp
│   ├── Text.cpp
│   └── main.cpp    # CLI interactiv
├── tests/          # Teste unitare (cadru minimal propriu)
│   ├── mini_test.h
│   └── test_main.cpp
├── documente/      # Documente .txt de probă
├── Makefile
├── CMakeLists.txt
├── README.md
└── DOCUMENTATIE.md
```

## Build și rulare

### Varianta A — Make (recomandat)
```bash
make            # compilează aplicația -> build/motor
make run        # compilează și rulează pe directorul documente/
make test       # compilează și rulează testele unitare
make clean      # șterge artefactele de build
```

### Varianta B — CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
./motor ../documente      # rulează aplicația
ctest --output-on-failure # rulează testele
```

### Compilare manuală (fără make/cmake)
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o motor
./motor documente
```

## Folosire
La pornire, programul afișează un banner, încarcă toate fișierele `.txt` din
directorul dat ca argument (implicit `documente`), construiește indexul și
afișează un meniu cu toate comenzile. Apoi acceptă, la promptul `cautare ▸`:

| Comandă              | Ce face                                              |
|----------------------|------------------------------------------------------|
| `cuvant`             | Caută documentele care conțin acel cuvânt            |
| `AND cuv1 cuv2 ...`  | Documente care conțin **TOATE** cuvintele            |
| `OR cuv1 cuv2 ...`   | Documente care conțin **CEL PUȚIN UN** cuvânt        |
| `:lista`             | Afișează documentele indexate                        |
| `:stats`             | Statistici despre index (nr. documente / cuvinte)    |
| `:meniu`             | Reafișează meniul de comenzi                         |
| `:clear`             | Curăță ecranul și reafișează banner-ul               |
| `:iesire`            | Închide programul                                    |

Fiecare căutare este afișată discret (gri) ca linie de jurnal și salvată în
fișierul `cautari.log`.

### Culori
Interfața folosește culori ANSI automat când rulează într-un terminal. Le poți
controla prin variabile de mediu:
```bash
NO_COLOR=1 ./build/motor documente        # dezactivează culorile
CLICOLOR_FORCE=1 ./build/motor | less -R  # forțează culorile chiar și prin pipe
```
Când output-ul e redirecționat într-un fișier, culorile se dezactivează singure.

## Testare
Testele acoperă: tokenizarea, template-ul `alatura`, `StopWords`, `Index`,
căutarea simplă/AND/OR, excepțiile (director/fișier invalid, listă goală),
pattern-ul Observer și încărcarea reală dintr-un director temporar.
```bash
make test
```

## Git
Proiectul este pregătit pentru un repository Git (vezi `.gitignore`).
Flux recomandat:
```bash
git init
git add .
git commit -m "Structura initiala a proiectului"
# dezvoltare pe branch-uri de feature, ex:
git checkout -b feature/cautare-booleana
```
