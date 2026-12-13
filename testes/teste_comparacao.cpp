#include "comparacao.hpp"
#include "geracao_dfs.hpp"

#include <cassert>
#include <iostream>

namespace {

Labirinto exemplo3x3(int, int, unsigned) {
    return carregarLabirinto("dados/exemplo_3x3.txt");
}

void testaExemplo3x3() {
    const Labirinto lab = exemplo3x3(3, 3, 0);
    const int becos = becosSemSaida(lab.grafo);
    const int passos = passosDeEaS(lab);
    const Medidas m = medir(exemplo3x3, 3, 3, 2);
    assert(becos == 2);
    assert(passos == 4);
    assert(m.becosMedios == 2 && m.caminhoMedio == 4);
}

void testaMediaDeDuasSementes() {
    int passos = 0;
    int becos = 0;
    for (unsigned s = 0; s < 2; ++s) {
        const Labirinto lab = gerarDfsIterativa(10, 10, s);
        passos += passosDeEaS(lab);
        becos += becosSemSaida(lab.grafo);
    }
    const Medidas m = medir(gerarDfsIterativa, 10, 10, 2);
    assert(m.caminhoMedio == passos / 2.0);
    assert(m.becosMedios == becos / 2.0);
}

}

int main() {
    testaExemplo3x3();
    testaMediaDeDuasSementes();
    std::cout << "teste_comparacao: ok\n";
    return 0;
}
