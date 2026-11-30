CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
CPPFLAGS = -Isrc -MMD -MP

OBJ      = build/obj
PROGRAMA = labirinto

MODULOS     = $(filter-out src/main.cpp,$(wildcard src/*.cpp))
OBJ_MODULOS = $(MODULOS:%.cpp=$(OBJ)/%.o)
TESTES      = $(patsubst testes/%.cpp,build/testes/%,$(wildcard testes/teste_*.cpp))

.PHONY: all test gerador dados bench clean
.SECONDARY:

# Build com um comando:
# SOMMERVILLE, Ian. Software engineering. 10. ed. Harlow: Pearson, 2016. p. 742.
all: $(PROGRAMA)

# Compilação separada e ligação:
# GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 47.
$(PROGRAMA): $(OBJ)/src/main.o $(OBJ_MODULOS)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/testes/%: $(OBJ)/testes/%.o $(OBJ_MODULOS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(OBJ)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: $(TESTES)
	@for t in $(TESTES); do ./$$t || exit 1; done

gerador dados bench:
	@echo "make $@: ainda não implementado"; exit 1

clean:
	rm -rf build $(PROGRAMA)

# Recompilação só do que mudou:
# SOMMERVILLE, Ian. Software engineering. 10. ed. Harlow: Pearson, 2016. p. 742.
-include $(wildcard $(OBJ)/src/*.d $(OBJ)/testes/*.d)
