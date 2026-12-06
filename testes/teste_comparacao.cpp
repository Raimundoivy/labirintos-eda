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
    const Medidas m = medir(exemplo3x3, 3, 3, 30);
    assert(becos == 2);
    assert(passos == 4);
    assert(m.becosMedios == 2 && m.caminhoMedio == 4);
}

void testaMediaDe30Sementes() {
    int passos = 0;
    int becos = 0;
    for (unsigned s = 0; s < 30; ++s) {
        const Labirinto lab = gerarDfsIterativa(10, 10, s);
        passos += passosDeEaS(lab);
        becos += becosSemSaida(lab.grafo);
    }
    const Medidas m = medir(gerarDfsIterativa, 10, 10, 30);
    assert(m.caminhoMedio == passos / 30.0);
    assert(m.becosMedios == becos / 30.0);
}

}

int main() {
    testaExemplo3x3();
    testaMediaDe30Sementes();
    std::cout << "teste_comparacao: ok\n";
    return 0;
}
