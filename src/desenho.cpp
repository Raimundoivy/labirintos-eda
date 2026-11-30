#include "desenho.hpp"

#include <ostream>

namespace {

char& celula(std::vector<std::string>& grade, const Grafo& g, int v) {
    return grade[2 * g.linha(v) + 1][2 * g.coluna(v) + 1];
}

char& passagem(std::vector<std::string>& grade, const Grafo& g, int u, int v) {
    return grade[g.linha(u) + g.linha(v) + 1][g.coluna(u) + g.coluna(v) + 1];
}

}

// Matriz de caracteres como vetor de linhas:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 114.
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

    for (std::size_t k = 0; k < marcas.caminho.size(); ++k) {
        celula(grade, g, marcas.caminho[k]) = simbolo::CAMINHO;
        if (k > 0) {
            passagem(grade, g, marcas.caminho[k - 1], marcas.caminho[k]) = simbolo::CAMINHO;
        }
    }
    for (int v : marcas.itens) {
        celula(grade, g, v) = simbolo::ITEM;
    }
    for (int v : marcas.moedas) {
        celula(grade, g, v) = simbolo::MOEDA;
    }

    if (lab.entrada == lab.saida) {
        celula(grade, g, lab.entrada) = simbolo::ENTRADA_E_SAIDA;
    } else {
        celula(grade, g, lab.entrada) = simbolo::ENTRADA;
        celula(grade, g, lab.saida) = simbolo::SAIDA;
    }
    return grade;
}

void imprimir(std::ostream& saida, const std::vector<std::string>& desenho) {
    for (const std::string& linha : desenho) {
        saida << linha << '\n';
    }
}
