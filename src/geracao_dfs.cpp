#include "geracao_dfs.hpp"
#include "pilha.hpp"

#include <random>

namespace {

int sortearNaoVisitada(const Grafo& g, int v, const std::vector<char>& visitado, std::mt19937& gerador) {
    int vizinhas[4];
    const int k = g.vizinhasNaGrade(v, vizinhas);
    int n = 0;
    for (int i = 0; i < k; ++i) {
        if (!visitado[vizinhas[i]]) {
            vizinhas[n++] = vizinhas[i];
        }
    }
    if (n == 0) {
        return -1;
    }
    return vizinhas[gerador() % n];
}

// Geração por DFS com volta atrás no beco:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 607.
// Invariante do laço: as células visitadas e as passagens abertas formam uma árvore,
// e as chamadas abertas guardam o caminho da entrada até v.
// Complexidade: O(L * C) de tempo no total das chamadas.
void visitar(Grafo& g, int v, std::vector<char>& visitado, std::mt19937& gerador) {
    visitado[v] = 1;
    int w;
    while ((w = sortearNaoVisitada(g, v, visitado, gerador)) != -1) {
        g.inserirAresta(v, w);
        visitar(g, w, visitado, gerador);
    }
}

}

// Complexidade: O(L * C) de tempo, e a recursão chega a L * C chamadas.
Labirinto gerarDfsRecursiva(int linhas, int colunas, unsigned semente) {
    Labirinto lab(linhas, colunas);
    std::vector<char> visitado(lab.grafo.numVertices());
    std::mt19937 gerador(semente);
    visitar(lab.grafo, lab.entrada, visitado, gerador);
    return lab;
}

// DFS iterativa com pilha explícita:
// MORIN, Pat. Open data structures: an introduction. Edmonton: AU Press, 2013. p. 259.
// Invariante do laço: a pilha guarda o caminho da entrada até a célula do topo,
// e as células visitadas e as passagens abertas formam uma árvore.
// Complexidade: O(L * C) de tempo e de espaço.
Labirinto gerarDfsIterativa(int linhas, int colunas, unsigned semente) {
    Labirinto lab(linhas, colunas);
    Grafo& g = lab.grafo;
    std::vector<char> visitado(g.numVertices());
    std::mt19937 gerador(semente);
    Pilha<int> pilha;
    visitado[lab.entrada] = 1;
    pilha.push(lab.entrada);
    while (!pilha.empty()) {
        const int v = pilha.top();
        const int w = sortearNaoVisitada(g, v, visitado, gerador);
        if (w == -1) {
            pilha.pop();
            continue;
        }
        g.inserirAresta(v, w);
        visitado[w] = 1;
        pilha.push(w);
    }
    return lab;
}
