#ifndef LEITORES_HPP
#define LEITORES_HPP

#include <string>
#include <vector>

using namespace std;

struct ItemLoja {
    int peso;
    int valor;
};

// Le uma grade LxC de inteiros nao negativos para rota de moedas.
bool lerArquivoMoedas(const string& caminho, vector<vector<int>>& grade);

// Le denominações inteiras positivas para o problema do troco.
bool lerArquivoLoja(const string& caminho, vector<int>& moedas);

// Le pares (peso, valor) inteiros positivos de itens.
bool lerArquivoItens(const string& caminho, vector<ItemLoja>& itens);

#endif