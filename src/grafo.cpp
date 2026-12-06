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

// Busca de v na lista de u:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 551.
// Invariante do laço: v não está nas posições 0 a k-1 do bloco de u.
// Complexidade: O(grau(u)).
int Grafo::posicao(int u, int v) const {
    const int inicio = bloco(u);
    for (int k = 0; k < grau_[u]; ++k) {
        if (adj_[inicio + k] == v) {
            return k;
        }
    }
    return -1;
}

// Complexidade: O(grau(u)).
bool Grafo::temAresta(int u, int v) const {
    return adjacentesNaGrade(u, v) && posicao(u, v) != -1;
}

// Aresta nas listas de u e de v:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 551.
// Complexidade: O(grau(u)).
void Grafo::inserirAresta(int u, int v) {
    if (!adjacentesNaGrade(u, v) || posicao(u, v) != -1) {
        return;
    }
    adj_[bloco(u) + grau_[u]] = v;
    ++grau_[u];
    adj_[bloco(v) + grau_[v]] = u;
    ++grau_[v];
    ++arestas_;
}

// Complexidade: O(grau(u)).
void Grafo::retirarDoBloco(int u, int v) {
    const int k = posicao(u, v);
    --grau_[u];
    adj_[bloco(u) + k] = adj_[bloco(u) + grau_[u]];
}

// Complexidade: O(grau(u) + grau(v)).
void Grafo::removerAresta(int u, int v) {
    if (!temAresta(u, v)) {
        return;
    }
    retirarDoBloco(u, v);
    retirarDoBloco(v, u);
    --arestas_;
}

Grafo::Vizinhos Grafo::vizinhos(int v) const {
    const int* inicio = adj_.data() + bloco(v);
    return {inicio, inicio + grau_[v]};
}
