#pragma once

#include <vector>

struct Item {
    double x;
    double y;
};

struct Par {
    int a;
    int b;
    double distancia;
};

// Os dois retornam os índices dos itens em itens, que precisa ter pelo menos 2 itens.
// Complexidade: Θ(n²) de tempo.
Par parForcaBruta(const std::vector<Item>& itens);

// Complexidade: T(n) = 2T(n/2) + Θ(n), ou seja, Θ(n lg n) de tempo e Θ(n) de espaço.
Par parMaisProximo(const std::vector<Item>& itens);
