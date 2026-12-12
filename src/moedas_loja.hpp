#ifndef MOEDAS_LOJA_HPP
#define MOEDAS_LOJA_HPP
#include <vector>

using namespace std;

struct Posicao{
    int linha;
    int coluna;

};

int rotaMoedasIngenua(const vector<vector<int>>& grade, int i = 0, int j = 0);

int rotaMoedasPD(const vector<vector<int>>& grade, vector<Posicao>& rota);

int trocoPD(const vector<int>& moedas, int valor);

int trocoGuloso(const vector<int>& moedas, int valor);

#endif