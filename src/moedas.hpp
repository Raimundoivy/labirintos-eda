#pragma once

#include <vector>

struct Posicao {
    int linha;
    int coluna;
};

int rotaMoedasIngenua(const std::vector<std::vector<int>>& grade, int i = 0, int j = 0);
int rotaMoedasPD(const std::vector<std::vector<int>>& grade, std::vector<Posicao>& rota);

int trocoPD(const std::vector<int>& moedas, int valor);
int trocoGuloso(const std::vector<int>& moedas, int valor);
