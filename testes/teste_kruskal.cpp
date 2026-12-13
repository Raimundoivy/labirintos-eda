#include "kruskal.hpp"
#include <cassert>
#include <iostream>
#include <vector>

// Conta quantas arestas existem no grafo (soma dos graus / 2)
int contarArestas(const Grafo& g) {
    long long somaGraus = 0;
    for (int v = 0; v < g.numVertices(); ++v) {
        somaGraus += g.grau(v);
    }
    return static_cast<int>(somaGraus / 2);
}

// Verifica se todas as celulas sao alcancaveis a partir da celula 0
bool ehConexo(const Grafo& g) {
    int n = g.numVertices();
    if (n <= 1) return true;

    std::vector<bool> visitado(n, false);
    std::vector<int> fila;
    fila.reserve(n);

    visitado[0] = true;
    fila.push_back(0);

    size_t inicio = 0;
    while (inicio < fila.size()) {
        int atual = fila[inicio++];
        for (int viz : g.vizinhos(atual)) {
            if (!visitado[viz]) {
                visitado[viz] = true;
                fila.push_back(viz);
            }
        }
    }

    return static_cast<int>(fila.size()) == n;
}

// Compara se dois grafos tem exatamente as mesmas conexoes
bool grafosIguais(const Grafo& a, const Grafo& b) {
    if (a.linhas() != b.linhas() || a.colunas() != b.colunas()) return false;
    for (int v = 0; v < a.numVertices(); ++v) {
        if (a.grau(v) != b.grau(v)) return false;
        const int* va = a.vizinhos(v).begin();
        const int* vb = b.vizinhos(v).begin();
        for (int k = 0; k < a.grau(v); ++k) {
            if (va[k] != vb[k]) return false;
        }
    }
    return true;
}

void testarCasoLimite1x1() {
    Grafo g = gerarKruskal<UnionFindOtimizado>(1, 1, 42);
    assert(g.numVertices() == 1);
    assert(g.grau(0) == 0);
    assert(contarArestas(g) == 0);
    assert(ehConexo(g));
}

void testarReprodutibilidade() {
    Grafo g1 = gerarKruskal<UnionFindOtimizado>(15, 15, 12345);
    Grafo g2 = gerarKruskal<UnionFindOtimizado>(15, 15, 12345);
    Grafo g3 = gerarKruskal<UnionFindOtimizado>(15, 15, 99999);

    assert(grafosIguais(g1, g2));
    assert(!grafosIguais(g1, g3));
}

void testar100SementesPerfeito() {
    const int L = 20;
    const int C = 25;
    for (unsigned semente = 1; semente <= 100; ++semente) {
        Grafo g = gerarKruskal<UnionFindOtimizado>(L, C, semente);
        // Grafo conexo com exatamente L*C - 1 arestas = arvore (labirinto perfeito)
        assert(contarArestas(g) == L * C - 1);
        assert(ehConexo(g));
    }
}

void testarGrande() {
    const int L = 500;
    const int C = 500;
    Grafo g = gerarKruskal<UnionFindOtimizado>(L, C, 777);
    assert(contarArestas(g) == L * C - 1);
    assert(ehConexo(g));
}

int main() {
    testarCasoLimite1x1();
    testarReprodutibilidade();
    testar100SementesPerfeito();
    testarGrande();
    std::cout << "teste_kruskal: ok\n";
    return 0;
}