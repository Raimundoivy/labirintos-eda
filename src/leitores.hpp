#pragma once

#include "par_mais_proximo.hpp"

#include <string>
#include <vector>

const int LIMITE_TROCO = 1000000;

struct Loja {
    std::vector<int> moedas;
    std::vector<int> valores;
};

// Os três lançam ErroArquivo quando o arquivo não abre ou foge do formato.
std::vector<std::vector<int>> lerMoedas(const std::string& caminho);
Loja lerLoja(const std::string& caminho);
std::vector<Item> lerItens(const std::string& caminho);