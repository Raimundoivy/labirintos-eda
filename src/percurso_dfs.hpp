#pragma once

#include "grafo.hpp"

struct PercursoDfs {
    std::vector<int> pred;
    std::vector<char> visitado;
    int retornoDe = -1;
    int retornoPara = -1;
};

PercursoDfs percorrerDfs(const Grafo& g, int origem);
