#include "desenho.hpp"

#include <ostream>

namespace {

// Invariante do laço: as células já percorridas de celulas têm a marca.
// Complexidade: Θ(k) de tempo, para k células.
void marcarCelulas(std::vector<std::string>& grade, const Grafo& g, const std::vector<int>& celulas, char marca) {
    for (int v : celulas) {
        celula(grade, g, v) = marca;
    }
}

// Invariante do laço: as passagens entre caminho[0] e caminho[k - 1] têm a marca do caminho.
// Complexidade: Θ(p + i + m) de tempo, para p células no caminho, i itens e m moedas.
void marcar(std::vector<std::string>& grade, const Labirinto& lab, const Marcas& marcas) {
    const Grafo& g = lab.grafo;
    marcarCelulas(grade, g, marcas.caminho, simbolo::CAMINHO);
    for (std::size_t k = 1; k < marcas.caminho.size(); ++k) {
        passagem(grade, g, marcas.caminho[k - 1], marcas.caminho[k]) = simbolo::CAMINHO;
    }
    marcarCelulas(grade, g, marcas.itens, simbolo::ITEM);
    marcarCelulas(grade, g, marcas.moedas, simbolo::MOEDA);

    celula(grade, g, lab.saida) = simbolo::SAIDA;
    celula(grade, g, lab.entrada) = simbolo::ENTRADA;
}

}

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

// Invariante do laço: as linhas anteriores do desenho já estão na saída.
// Complexidade: Θ(L * C) de tempo.
void imprimir(std::ostream& saida, const std::vector<std::string>& desenho) {
    for (const std::string& linha : desenho) {
        saida << linha << '\n';
    }
}
