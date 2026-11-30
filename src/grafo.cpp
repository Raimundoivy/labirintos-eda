#include "grafo.hpp"

#include <cstdlib>

// Complexidade: Θ(L * C) de tempo e de espaço.
Grafo::Grafo(int numLinhas, int numColunas) : linhas_(numLinhas), colunas_(numColunas) {
    adj_.resize(numVertices() * GRAU_MAXIMO);
    grau_.resize(numVertices());
}

// Quatro vizinhos da célula na grade:
// DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 160.
bool Grafo::adjacentesNaGrade(int u, int v) const {
    if (!valido(u) || !valido(v)) {
        return false;
    }
    return std::abs(linha(u) - linha(v)) + std::abs(coluna(u) - coluna(v)) == 1;
}

// Busca de v na lista de u:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 551.
// Invariante do laço: v não está nas posições 0 a k-1 do bloco de u.
// Complexidade: O(grau(u)):
// MORIN, Pat. Open data structures: an introduction. Edmonton: AU Press, 2013. p. 255.
bool Grafo::temAresta(int u, int v) const {
    if (!valido(u) || !valido(v)) {
        return false;
    }
    const int inicio = bloco(u);
    for (int k = 0; k < grau_[u]; ++k) {
        if (adj_[inicio + k] == v) {
            return true;
        }
    }
    return false;
}

// Aresta nas listas de u e de v:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 551.
// Complexidade: O(grau(u)).
void Grafo::inserirAresta(int u, int v) {
    if (!adjacentesNaGrade(u, v) || temAresta(u, v)) {
        return;
    }
    adj_[bloco(u) + grau_[u]] = v;
    ++grau_[u];
    adj_[bloco(v) + grau_[v]] = u;
    ++grau_[v];
    ++arestas_;
}

// Remoção pela troca com o último:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 350.
// Invariante do laço: v não está nas posições 0 a k-1 do bloco de u.
// Complexidade: O(grau(u)).
bool Grafo::retirarDoBloco(int u, int v) {
    const int inicio = bloco(u);
    const int ultimo = grau_[u] - 1;
    for (int k = 0; k <= ultimo; ++k) {
        if (adj_[inicio + k] == v) {
            adj_[inicio + k] = adj_[inicio + ultimo];
            --grau_[u];
            return true;
        }
    }
    return false;
}

// Complexidade: O(grau(u) + grau(v)).
void Grafo::removerAresta(int u, int v) {
    if (valido(u) && valido(v) && retirarDoBloco(u, v)) {
        retirarDoBloco(v, u);
        --arestas_;
    }
}

Grafo::Vizinhos Grafo::vizinhos(int v) const {
    const int* inicio = adj_.data() + bloco(v);
    return {inicio, inicio + grau_[v]};
}
