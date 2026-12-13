#include "grafo.hpp"

#include <cstdlib>

bool dimensoesValidas(long long L, long long C) {
    return L >= 1 && C >= 1 && L <= MAX_VERTICES && C <= MAX_VERTICES && L * C <= MAX_VERTICES;
}

bool Grade::adjacentesNaGrade(int u, int v) const {
    return valido(u) && valido(v) && std::abs(linha(u) - linha(v)) + std::abs(coluna(u) - coluna(v)) == 1;
}

int Grade::vizinhasNaGrade(int v, int vizinhas[]) const {
    int n = 0;
    if (linha(v) > 0) {
        vizinhas[n++] = v - colunas_;
    }
    if (linha(v) < linhas_ - 1) {
        vizinhas[n++] = v + colunas_;
    }
    if (coluna(v) > 0) {
        vizinhas[n++] = v - 1;
    }
    if (coluna(v) < colunas_ - 1) {
        vizinhas[n++] = v + 1;
    }
    return n;
}

// Complexidade: Θ(L * C) de tempo e de espaço.
Grafo::Grafo(int numLinhas, int numColunas) : Grade(numLinhas, numColunas) {
    adj_.resize(numVertices() * GRAU_MAXIMO);
    grau_.resize(numVertices());
}

// Complexidade: O(1).
void Grafo::inserirAresta(int u, int v) {
    if (!adjacentesNaGrade(u, v)) {
        return;
    }
    adj_[bloco(u) + grau_[u]] = v;
    ++grau_[u];
    adj_[bloco(v) + grau_[v]] = u;
    ++grau_[v];
}

Grafo::Vizinhos Grafo::vizinhos(int v) const {
    const int* inicio = adj_.data() + bloco(v);
    return {inicio, inicio + grau_[v]};
}
