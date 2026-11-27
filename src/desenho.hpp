#pragma once

#include "labirinto.hpp"

#include <iosfwd>
#include <string>
#include <vector>

struct Marcas {
    std::vector<int> caminho;
    std::vector<int> moedas;
    std::vector<int> itens;
};

std::vector<std::string> desenhar(const Labirinto& lab, const Marcas& marcas = {});
void imprimir(std::ostream& saida, const std::vector<std::string>& desenho);
