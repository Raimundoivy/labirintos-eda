#include "geracao_dfs.hpp"
#include "labirinto.hpp"
#include "verificacao.hpp"

#include <cassert>
#include <iostream>
#include <vector>

namespace {

void testaCicloFeitoAMao() {
    Labirinto lab(2, 2);
    const int arestas[][2] = {{0, 1}, {1, 3}, {3, 2}, {2, 0}};
    for (const auto& a : arestas) {
        lab.grafo.inserirAresta(a[0], a[1]);
    }
    const Verificacao r = verificar(lab);
    assert((r.ciclo == std::vector<int>{2, 3, 1, 0}));
    assert(r.inalcancavel == -1);
}

void testaCelulaIsolada() {
    Labirinto lab = carregarLabirinto("dados/exemplo_3x3.txt");
    lab.grafo.removerAresta(3, 4);
    const Verificacao r = verificar(lab);
    assert(r.ciclo.empty());
    assert(r.inalcancavel == 4);
}

void testaIterativaEm1000x1000() {
    const Labirinto lab = gerarDfsIterativa(1000, 1000, 42);
    assert(verificar(lab).perfeito());
}

}

int main() {
    testaCicloFeitoAMao();
    testaCelulaIsolada();
    testaIterativaEm1000x1000();
    std::cout << "teste_dfs: ok\n";
    return 0;
}
