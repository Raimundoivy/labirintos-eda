#pragma once

#include "labirinto.hpp"

#include <vector>

// Labirinto perfeito como árvore, conexa e sem ciclo:
// SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 520.
struct Verificacao {
    std::vector<int> ciclo;
    int inalcancavel = -1;

    bool perfeito() const { return ciclo.empty() && inalcancavel == -1; }
};

Verificacao verificar(const Labirinto& lab);
