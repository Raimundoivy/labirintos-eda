#include "verificacao.hpp"
#include "pilha.hpp"

namespace {

struct PercursoDfs {
    std::vector<int> pred;
    std::vector<char> visitado;
    int retornoDe = -1;
    int retornoPara = -1;
};

// Aresta de retorno e vetor de pais na DFS:
// DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 408.
void visitar(PercursoDfs& p, Pilha<int>& pilha, int v, int w) {
    if (!p.visitado[w]) {
        p.visitado[w] = 1;
        p.pred[w] = v;
        pilha.push(w);
        return;
    }
    if (w != p.pred[v] && p.retornoDe == -1) {
        p.retornoDe = v;
        p.retornoPara = w;
    }
}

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
        visitar(p, pilha, v, w);
    }
    return p;
}

// Invariante do laço: ciclo tem o caminho de pais de retornoDe até x, sem x.
// Complexidade: O(L * C) de tempo.
std::vector<int> cicloPelosPais(const PercursoDfs& p) {
    std::vector<int> ciclo;
    for (int x = p.retornoDe; x != p.retornoPara; x = p.pred[x]) {
        ciclo.push_back(x);
    }
    ciclo.push_back(p.retornoPara);
    return ciclo;
}

// Invariante do laço: as células 0 a v-1 foram visitadas.
// Complexidade: O(L * C) de tempo.
int primeiraInalcancavel(const std::vector<char>& visitado) {
    const int n = visitado.size();
    for (int v = 0; v < n; ++v) {
        if (!visitado[v]) {
            return v;
        }
    }
    return -1;
}

}

// Perfeito quando a DFS da entrada não acha aresta de retorno e visita todas as células.
// Complexidade: O(L * C) de tempo e de espaço.
Verificacao verificar(const Labirinto& lab) {
    const PercursoDfs p = percorrerDfs(lab.grafo, lab.entrada);
    Verificacao r;
    if (p.retornoDe != -1) {
        r.ciclo = cicloPelosPais(p);
    }
    r.inalcancavel = primeiraInalcancavel(p.visitado);
    return r;
}
