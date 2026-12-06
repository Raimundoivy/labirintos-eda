#pragma once

#include "grafo.hpp"

#include <random>

int sortearNaoVisitada(const Grafo& g, int v, const std::vector<char>& visitado, std::mt19937& gerador);
