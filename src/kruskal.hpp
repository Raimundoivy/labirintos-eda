#ifndef KRUSKAL_HPP
#define KRUSKAL_HPP

#include "mergesort.hpp"
#include "grafo.hpp"
#include "union_find.hpp"
#include <cstdint>
#include <random>
#include <utility>

struct Parede {
    int u;
    int v;
    uint32_t peso;
};

// Invariante do laço principal: as arestas inseridas em g formam uma floresta, cada conjunto de uf
// é uma árvore dessa floresta, e derrubadas conta as arestas inseridas.
// Complexidade: O(n lg n) de tempo com o union-find otimizado, pelo mergesort das paredes, e O(n²) com o ingênuo,
// cujo findSet custa O(n); Θ(n) de espaço, para n = L * C.
template<typename UF>
Grafo gerarKruskal(int linhas, int colunas, unsigned semente) {
    Grafo g(linhas, colunas);
    int n = g.numVertices();
    if (n <= 1) {
        return g;
    }

    std::mt19937 rng(semente);
    std::vector<Parede> paredes;
    paredes.reserve(static_cast<size_t>(linhas - 1) * colunas + static_cast<size_t>(linhas) * (colunas - 1));
    

    auto proximo = [&](uint32_t limite) -> uint32_t {
        return rng() % limite;
    };

    uint32_t idPeso = 0;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            int u = g.vertice(i, j);
            if (j + 1 < colunas) {
                paredes.push_back({u, g.vertice(i, j + 1), idPeso++});
            }
            if (i + 1 < linhas) {
                paredes.push_back({u, g.vertice(i + 1, j), idPeso++});
            }
        }
    }

    for (size_t i = paredes.size() - 1; i > 0; --i) {
        size_t j = proximo(static_cast<uint32_t>(i + 1)); 
        std::swap(paredes[i].peso, paredes[j].peso);
    }

    mergesort(paredes, [](const Parede& a, const Parede& b) {return a.peso < b.peso;});

    UF uf(n);
    int derrubadas = 0;
    for (const Parede& p : paredes) {
        if (uf.findSet(p.u) != uf.findSet(p.v)) {
            uf.unionFind(p.u, p.v);
            g.inserirAresta(p.u, p.v);
            if (++derrubadas == n - 1) {
                break;
            }
        }
    }

    return g;

}

#endif