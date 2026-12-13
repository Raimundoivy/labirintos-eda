#pragma once

#include "labirinto.hpp"

constexpr int LIMITE_DFS_RECURSIVA = 100 * 100;

Labirinto gerarDfsRecursiva(int linhas, int colunas, unsigned semente);
Labirinto gerarDfsIterativa(int linhas, int colunas, unsigned semente);
