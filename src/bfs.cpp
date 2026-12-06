#include "bfs.hpp"

#include "fila.hpp"

// BFS com fila FIFO para o caminho mais curto:
// SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 538.
// Invariante do laço: a fila tem as células em ordem de dist, com no máximo duas distâncias,
// e dist[w] é o menor número de passos da entrada até cada célula visitada w.
// Complexidade: O(L * C) de tempo e de espaço.
Bfs bfs(const Labirinto& lab) {
    const Grafo& g = lab.grafo;
    Bfs b{std::vector<int>(g.numVertices(), -1), std::vector<int>(g.numVertices(), -1)};
    Fila<int> fila;
    b.dist[lab.entrada] = 0;
    fila.enqueue(lab.entrada);
    while (!fila.empty()) {
        const int v = fila.front();
        fila.dequeue();
        for (int w : g.vizinhos(v)) {
            if (b.dist[w] == -1) {
                b.dist[w] = b.dist[v] + 1;
                b.pred[w] = v;
                fila.enqueue(w);
            }
        }
    }
    return b;
}
