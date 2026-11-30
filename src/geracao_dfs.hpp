#pragma once

#include "labirinto.hpp"

// Limite da DFS recursiva:
// MORIN, Pat. Open data structures: an introduction. Edmonton: AU Press, 2013. p. 259.
constexpr int LIMITE_DFS_RECURSIVA = 100 * 100;

Labirinto gerarDfsRecursiva(int linhas, int colunas, unsigned semente);
Labirinto gerarDfsIterativa(int linhas, int colunas, unsigned semente);
