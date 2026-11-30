#include "caminho.hpp"
#include "labirinto.hpp"

#include <cassert>
#include <iostream>
#include <vector>

namespace {

void testaExemplo3x3() {
    const Labirinto lab = carregarLabirinto("dados/exemplo_3x3.txt");
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((caminho == std::vector<int>{0, 1, 2, 5, 8}));
}

void testa1x1() {
    const Labirinto lab(1, 1);
    const std::vector<int> caminho = caminhoAte(bfs(lab), lab.saida);
    assert((caminho == std::vector<int>{0}));
}

}

int main() {
    testaExemplo3x3();
    testa1x1();
    std::cout << "teste_bfs: ok\n";
    return 0;
}
