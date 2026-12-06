#include "caminho.hpp"

#include <algorithm>

// Caminho pelo vetor de pais:
// SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 535.
// Complexidade: O(L * C) de tempo.
std::vector<int> caminhoAte(const Bfs& b, int destino) {
    std::vector<int> caminho;
    if (b.dist[destino] == -1) {
        return caminho;
    }
    for (int v = destino; v != -1; v = b.pred[v]) {
        caminho.push_back(v);
    }
    std::reverse(caminho.begin(), caminho.end());
    return caminho;
}

// Complexidade: O(L * C) de tempo.
int maisDistante(const Bfs& b) {
    return std::max_element(b.dist.begin(), b.dist.end()) - b.dist.begin();
}
