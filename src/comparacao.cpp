#include "comparacao.hpp"

#include "bfs.hpp"

// Invariante do laço: becos é o número de células de grau 1 entre 0 e v-1.
// Complexidade: Θ(L * C) de tempo.
int becosSemSaida(const Grafo& g) {
    int becos = 0;
    for (int v = 0; v < g.numVertices(); ++v) {
        becos += g.grau(v) == 1;
    }
    return becos;
}

// Complexidade: O(L * C) de tempo e de espaço, pela BFS.
int passosDeEaS(const Labirinto& lab) {
    return bfs(lab).dist[lab.saida];
}

// Invariante do laço: m tem as somas das medidas dos labirintos das sementes 0 a s-1.
// Complexidade: sementes vezes o tempo do gerador mais O(L * C).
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
