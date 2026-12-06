#include "marcas.hpp"

#include "desenho.hpp"

namespace {

void marcarCelulas(std::vector<std::string>& grade, const Grafo& g, const std::vector<int>& celulas, char marca) {
    for (int v : celulas) {
        celula(grade, g, v) = marca;
    }
}

}

void marcar(std::vector<std::string>& grade, const Labirinto& lab, const Marcas& marcas) {
    const Grafo& g = lab.grafo;
    marcarCelulas(grade, g, marcas.caminho, simbolo::CAMINHO);
    for (std::size_t k = 1; k < marcas.caminho.size(); ++k) {
        passagem(grade, g, marcas.caminho[k - 1], marcas.caminho[k]) = simbolo::CAMINHO;
    }
    marcarCelulas(grade, g, marcas.itens, simbolo::ITEM);
    marcarCelulas(grade, g, marcas.moedas, simbolo::MOEDA);

    celula(grade, g, lab.entrada) = simbolo::ENTRADA;
    celula(grade, g, lab.saida) = simbolo::SAIDA;
    if (lab.entrada == lab.saida) {
        celula(grade, g, lab.entrada) = simbolo::ENTRADA_E_SAIDA;
    }
}
