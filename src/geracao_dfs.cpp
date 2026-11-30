#include "geracao_dfs.hpp"

#include "pilha.hpp"

#include <random>
#include <vector>

namespace {

int naoVisitados(const Grafo& g, int v, const std::vector<char>& visitado, int candidatos[]) {
    const int C = g.colunas();
    int n = 0;
    if (g.linha(v) > 0 && !visitado[v - C]) {
        candidatos[n++] = v - C;
    }
    if (g.linha(v) < g.linhas() - 1 && !visitado[v + C]) {
        candidatos[n++] = v + C;
    }
    if (g.coluna(v) > 0 && !visitado[v - 1]) {
        candidatos[n++] = v - 1;
    }
    if (g.coluna(v) < C - 1 && !visitado[v + 1]) {
        candidatos[n++] = v + 1;
    }
    return n;
}

// Invariante do laço: as células visitadas e as passagens abertas formam uma árvore.
void visitar(Grafo& g, int v, std::vector<char>& visitado, std::mt19937& gerador) {
    visitado[v] = 1;
    int candidatos[4];
    int n;
    while ((n = naoVisitados(g, v, visitado, candidatos)) > 0) {
        const int w = candidatos[gerador() % n];
        g.inserirAresta(v, w);
        visitar(g, w, visitado, gerador);
    }
}

}

// Geração por DFS com volta atrás no beco:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 607.
// Complexidade: O(L * C) de tempo, e a recursão chega a L * C chamadas.
Labirinto gerarDfsRecursiva(int linhas, int colunas, unsigned semente) {
    Labirinto lab(linhas, colunas);
    std::vector<char> visitado(lab.grafo.numVertices(), 0);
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
    std::vector<char> visitado(g.numVertices(), 0);
    std::mt19937 gerador(semente);
    Pilha<int> pilha;
    visitado[lab.entrada] = 1;
    pilha.push(lab.entrada);
    int candidatos[4];
    while (!pilha.empty()) {
        const int v = pilha.top();
        const int n = naoVisitados(g, v, visitado, candidatos);
        if (n == 0) {
            pilha.pop();
            continue;
        }
        const int w = candidatos[gerador() % n];
        g.inserirAresta(v, w);
        visitado[w] = 1;
        pilha.push(w);
    }
    return lab;
}
