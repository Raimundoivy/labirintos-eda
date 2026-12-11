#include "grafo.hpp"

#include <cassert>
#include <iostream>

namespace {

const int ARESTAS_3X3[][2] = {{0, 1}, {1, 2}, {2, 5}, {3, 4}, {3, 6}, {5, 8}, {6, 7}, {7, 8}};

void testaNumeracao() {
    Grafo g(3, 4);
    assert(g.vertice(0, 3) == 3);
    assert(g.vertice(1, 0) == 4);
    assert(g.vertice(2, 3) == 11);
    assert(g.linha(11) == 2 && g.coluna(11) == 3);
}

void testaExemplo3x3() {
    Grafo g(3, 3);
    for (const auto& a : ARESTAS_3X3) {
        g.inserirAresta(a[0], a[1]);
    }
    assert(g.numArestas() == 8);
    const int grauEsperado[] = {1, 2, 2, 2, 1, 2, 2, 2, 2};
    for (int v = 0; v < g.numVertices(); ++v) {
        assert(g.grau(v) == grauEsperado[v]);
    }
}

// Casos especiais e limites:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011.
void testaArestasRecusadas() {
    Grafo g(3, 4);
    g.inserirAresta(0, 5);
    g.inserirAresta(3, 4);
    g.inserirAresta(0, 12);
    assert(g.numArestas() == 0);
}

}

int main() {
    testaNumeracao();
    testaExemplo3x3();
    testaArestasRecusadas();
    std::cout << "teste_grafo: ok\n";
    return 0;
}
