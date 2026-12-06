#include "desenho.hpp"

#include <ostream>

// Invariante do laço principal: as células dos vértices 0 a v-1 estão abertas,
// e as arestas desses vértices já abriram as suas passagens.
// Complexidade: Θ(L * C) de tempo e de espaço.
std::vector<std::string> desenhar(const Labirinto& lab, const Marcas& marcas) {
    const Grafo& g = lab.grafo;
    std::vector<std::string> grade(2 * g.linhas() + 1, std::string(2 * g.colunas() + 1, simbolo::PAREDE));

    for (int v = 0; v < g.numVertices(); ++v) {
        celula(grade, g, v) = simbolo::PASSAGEM;
        for (int w : g.vizinhos(v)) {
            passagem(grade, g, v, w) = simbolo::PASSAGEM;
        }
    }

    marcar(grade, lab, marcas);
    return grade;
}

void imprimir(std::ostream& saida, const std::vector<std::string>& desenho) {
    for (const std::string& linha : desenho) {
        saida << linha << '\n';
    }
}
