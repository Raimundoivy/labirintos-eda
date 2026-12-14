#pragma once

#include "par_mais_proximo.hpp"

#include <string>

using namespace std;
const int LIMITE_TROCO = 1000000;

struct Loja {
    vector<int> moedas;
    vector<int> valores;
};

// Os três lançam ErroArquivo quando o arquivo não abre ou foge do formato.
vector<vector<int>> lerMoedas(const string& caminho);
Loja lerLoja(const string& caminho);
vector<Item> lerItens(const string& caminho);
