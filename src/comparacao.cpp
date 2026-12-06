#include "comparacao.hpp"

#include "bfs.hpp"

int becosSemSaida(const Grafo& g) {
    int becos = 0;
    for (int v = 0; v < g.numVertices(); ++v) {
        becos += g.grau(v) == 1;
    }
    return becos;
}

int passosDeEaS(const Labirinto& lab) {
    return bfs(lab).dist[lab.saida];
}

Medidas medir(Gerador gerar, int linhas, int colunas, int sementes) {
    Medidas m;
    for (int s = 0; s < sementes; ++s) {
        const Labirinto lab = gerar(linhas, colunas, s);
        m.caminhoMedio += passosDeEaS(lab);
        m.becosMedios += becosSemSaida(lab.grafo);
    }
    m.caminhoMedio /= sementes;
    m.becosMedios /= sementes;
    return m;
}
