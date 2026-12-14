#include "bfs.hpp"
#include <cassert>
#include <iostream>

namespace {

void testaExemplo3x3() {
    const Labirinto lab = carregarLabirinto("dados/exemplo_3x3.txt");
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((caminho == std::vector<int>{0, 1, 2, 5, 8}));
}

void testaSalaAberta() {
    Labirinto lab(3, 3);
    for (int v = 0; v < lab.grafo.numVertices(); ++v) {
        lab.grafo.inserirAresta(v, v + 1);
        lab.grafo.inserirAresta(v, v + 3);
    }
    lab.saida = 2;
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((caminho == std::vector<int>{0, 1, 2}));
}

void testa1x1() {
    const Labirinto lab(1, 1);
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((caminho == std::vector<int>{0}));
}

}

int main() {
    testaExemplo3x3();
    testaSalaAberta();
    testa1x1();
    std::cout << "teste_bfs: ok\n";
    return 0;
}
