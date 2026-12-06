#pragma once

#include "labirinto.hpp"

struct Marcas {
    std::vector<int> caminho;
    std::vector<int> moedas;
    std::vector<int> itens;
};

void marcar(std::vector<std::string>& grade, const Labirinto& lab, const Marcas& marcas);
