CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
CPPFLAGS = -Isrc -MMD -MP

OBJ      = build/obj
PROGRAMA = labirinto

MODULOS     = $(filter-out src/main.cpp,$(wildcard src/*.cpp))
OBJ_MODULOS = $(MODULOS:%.cpp=$(OBJ)/%.o)
TESTES      = $(patsubst testes/%.cpp,build/testes/%,$(wildcard testes/teste_*.cpp))

.PHONY: all test

all: $(PROGRAMA)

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

-include $(wildcard $(OBJ)/src/*.d $(OBJ)/testes/*.d)
