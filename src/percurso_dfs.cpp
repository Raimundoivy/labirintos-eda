#include "percurso_dfs.hpp"

#include "pilha.hpp"

// Ciclo pela aresta de retorno e pelos pais:
// DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 408.
// Invariante do laço: a pilha guarda o caminho de pais da origem até o topo,
// e pred[w] é o pai de cada célula visitada w.
// Complexidade: O(L * C) de tempo e de espaço.
PercursoDfs percorrerDfs(const Grafo& g, int origem) {
    PercursoDfs p{std::vector<int>(g.numVertices(), -1), std::vector<char>(g.numVertices())};
    std::vector<unsigned char> proximo(g.numVertices());
    Pilha<int> pilha;
    p.visitado[origem] = 1;
    pilha.push(origem);
    while (!pilha.empty()) {
        const int v = pilha.top();
        if (proximo[v] == g.grau(v)) {
            pilha.pop();
            continue;
        }
        const int w = g.vizinhos(v).begin()[proximo[v]];
        ++proximo[v];
        if (!p.visitado[w]) {
            p.visitado[w] = 1;
            p.pred[w] = v;
            pilha.push(w);
            continue;
        }
        if (w != p.pred[v] && p.retornoDe == -1) {
            p.retornoDe = v;
            p.retornoPara = w;
        }
    }
    return p;
}
