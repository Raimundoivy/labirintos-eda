#pragma once

#include "labirinto.hpp"

struct Verificacao {
    std::vector<int> ciclo;
    int inalcancavel = -1;

    // Labirinto perfeito como árvore, conexa e sem ciclo:
    // SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 520.
    bool perfeito() const { return ciclo.empty() && inalcancavel == -1; }
};

Verificacao verificar(const Labirinto& lab);
