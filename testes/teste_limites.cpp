#include "bfs.hpp"
#include "geracao_dfs.hpp"
#include "verificacao.hpp"

#include <cassert>
#include <iostream>

namespace {

void testa1x1() {
    const Labirinto lab = carregarLabirinto("dados/limites/1x1.txt");
    const Labirinto recursiva = gerarDfsRecursiva(1, 1, 7);
    const Labirinto iterativa = gerarDfsIterativa(1, 1, 7);
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert(lab.entrada == 0 && lab.saida == 0);
    assert(verificar(lab).perfeito());
    assert((caminho == std::vector<int>{0}));
    assert(verificar(recursiva).perfeito());
    assert(verificar(iterativa).perfeito());
}

void testa1x1SoComASaida() {
    const Labirinto lab = carregarLabirinto("dados/limites/1x1_so_saida.txt");
    assert(lab.entrada == 0 && lab.saida == 0);
}

void testaSalaAberta() {
    const Labirinto lab = carregarLabirinto("dados/limites/sala_aberta.txt");
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    for (int v = 0; v < lab.grafo.numVertices(); ++v) {
        assert(lab.grafo.grau(v) == 2);
    }
    assert(verificar(lab).ciclo.size() == 4);
    assert(caminho.size() == 3);
}

void testaCiclo() {
    const Labirinto lab = carregarLabirinto("dados/limites/ciclo.txt");
    const Verificacao r = verificar(lab);
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((r.ciclo == std::vector<int>{2, 3, 1, 0}));
    assert(r.inalcancavel == -1);
    assert(caminho.size() == 3);
}

void testaCelulaIsolada() {
    const Labirinto lab = carregarLabirinto("dados/limites/celula_isolada.txt");
    const Verificacao r = verificar(lab);
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert(r.ciclo.empty());
    assert(r.inalcancavel == 4);
    assert(caminho.size() == 5);
}

void testaSaidaInalcancavel() {
    const Labirinto lab = carregarLabirinto("dados/limites/saida_inalcancavel.txt");
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert(verificar(lab).inalcancavel == 1);
    assert(caminho.empty());
}

}

int main() {
    testa1x1();
    testa1x1SoComASaida();
    testaCiclo();
    testaSalaAberta();
    testaCelulaIsolada();
    testaSaidaInalcancavel();
    std::cout << "teste_limites: ok\n";
    return 0;
}
