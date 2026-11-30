#pragma once

#include "labirinto.hpp"

#include <vector>

struct Verificacao {
    std::vector<int> ciclo;
    int inalcancavel = -1;

    bool perfeito() const { return ciclo.empty() && inalcancavel == -1; }
};

Verificacao verificar(const Labirinto& lab);
