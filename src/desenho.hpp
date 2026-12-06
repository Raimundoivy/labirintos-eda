#pragma once

#include "labirinto.hpp"

#include <iosfwd>

struct Marcas {
    std::vector<int> caminho;
    std::vector<int> moedas;
    std::vector<int> itens;
};

inline char& celula(std::vector<std::string>& grade, const Grafo& g, int v) {
    return grade[2 * g.linha(v) + 1][2 * g.coluna(v) + 1];
}

inline char& passagem(std::vector<std::string>& grade, const Grafo& g, int u, int v) {
    return grade[g.linha(u) + g.linha(v) + 1][g.coluna(u) + g.coluna(v) + 1];
}

std::vector<std::string> desenhar(const Labirinto& lab, const Marcas& marcas = {});
void imprimir(std::ostream& saida, const std::vector<std::string>& desenho);
