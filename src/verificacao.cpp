#include "verificacao.hpp"

#include "pilha.hpp"

// Labirinto perfeito como árvore, conexa e sem ciclo:
// SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 520.
// Ciclo pela aresta de retorno e pelos pais:
// DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 408.
// Invariante do laço: a pilha guarda o caminho de pais da entrada até o topo,
// e pred[w] é o pai de cada célula visitada w.
// Complexidade: O(L * C) de tempo e de espaço.
Verificacao verificar(const Labirinto& lab) {
    const Grafo& g = lab.grafo;
    std::vector<int> pred(g.numVertices(), -1);
    std::vector<char> visitado(g.numVertices(), 0);
    std::vector<unsigned char> proximo(g.numVertices(), 0);
    Verificacao r;
    Pilha<int> pilha;
    visitado[lab.entrada] = 1;
    pilha.push(lab.entrada);
    while (!pilha.empty()) {
        const int v = pilha.top();
        if (proximo[v] == g.grau(v)) {
            pilha.pop();
            continue;
        }
        const int w = g.vizinhos(v).begin()[proximo[v]];
        ++proximo[v];
        if (w == pred[v]) {
            continue;
        }
        if (!visitado[w]) {
            visitado[w] = 1;
            pred[w] = v;
            pilha.push(w);
        } else if (r.ciclo.empty()) {
            for (int x = v; x != w; x = pred[x]) {
                r.ciclo.push_back(x);
            }
            r.ciclo.push_back(w);
        }
    }
    for (int v = 0; v < g.numVertices() && r.inalcancavel == -1; ++v) {
        if (!visitado[v]) {
            r.inalcancavel = v;
        }
    }
    return r;
}
