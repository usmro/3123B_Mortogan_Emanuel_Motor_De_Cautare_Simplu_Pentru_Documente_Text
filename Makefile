# ============================================================================
# Makefile pentru "Motor de Cautare Simplu pentru Documente Text"
# Compilator standard: g++ (C++17). Fara dependinte externe.
# ============================================================================

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -MMD -MP
BUILD    := build

# Sursele bibliotecii (toate din src/, mai putin main.cpp).
LIB_SRC  := $(filter-out src/main.cpp, $(wildcard src/*.cpp))
LIB_OBJ  := $(patsubst src/%.cpp, $(BUILD)/%.o, $(LIB_SRC))

MAIN_OBJ := $(BUILD)/main.o
TEST_SRC := tests/test_main.cpp

APP      := $(BUILD)/motor
TESTBIN  := $(BUILD)/teste

# Tinta implicita: construieste aplicatia.
.PHONY: all
all: $(APP)

# --- Aplicatia principala ---
$(APP): $(LIB_OBJ) $(MAIN_OBJ)
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) $^ -o $@
	@echo "==> Aplicatie compilata: $(APP)"

# --- Compilarea obiectelor din src/ ---
$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# --- Build + rulare teste unitare ---
.PHONY: test
test: $(TESTBIN)
	@echo "==> Rulez testele unitare..."
	@./$(TESTBIN)

$(TESTBIN): $(LIB_OBJ) $(TEST_SRC)
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -Itests $(LIB_OBJ) $(TEST_SRC) -o $@

# --- Rulare rapida a aplicatiei pe documentele de proba ---
.PHONY: run
run: $(APP)
	./$(APP) documente

# --- Curatare ---
.PHONY: clean
clean:
	rm -rf $(BUILD)
	@echo "==> Curatat."

# Include dependentele de headere generate automat (-MMD). Astfel, o
# modificare intr-un fisier .h declanseaza recompilarea fisierelor afectate.
-include $(BUILD)/*.d
