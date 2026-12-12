#include "leitores.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <random>

namespace {

void conferir(const std::vector<Item>& itens, const Par& par) {
    assert(par.a != par.b);
    const Item& p = itens[par.a];
    const Item& q = itens[par.b];
    const double esperada = std::hypot(p.x - q.x, p.y - q.y);
    assert(par.distancia == esperada);
}

void testaAMao() {
    const std::vector<Item> itens = lerItens("dados/itens.txt");
    const Par par = parMaisProximo(itens);
    conferir(itens, par);
    const double esperada = std::hypot(0.5, 1.0);
    const Par bruta = parForcaBruta(itens);
    assert(par.distancia == esperada && bruta.distancia == esperada);
}

void testaRepetidos() {
    const std::vector<Item> itens = lerItens("dados/limites/itens_repetidos.txt");
    const Par par = parMaisProximo(itens);
    conferir(itens, par);
    assert(par.distancia == 0.0);
}

void testaMesmoX() {
    const std::vector<Item> itens = {{3, 9}, {3, 1}, {3, 4}, {3, 7}, {3, 0}};
    const Par par = parMaisProximo(itens);
    assert(par.distancia == 1.0);
}

void testaAleatoriosContraForcaBruta() {
    std::mt19937 gerador(42);
    std::uniform_int_distribution<int> coordenada(0, 50);
    for (int n = 2; n <= 300; ++n) {
        std::vector<Item> itens(n);
        for (Item& item : itens) {
            item = {static_cast<double>(coordenada(gerador)), static_cast<double>(coordenada(gerador))};
        }
        const Par par = parMaisProximo(itens);
        conferir(itens, par);
        const Par bruta = parForcaBruta(itens);
        assert(par.distancia == bruta.distancia);
    }
}

}

int main() {
    testaAMao();
    testaRepetidos();
    testaMesmoX();
    testaAleatoriosContraForcaBruta();
    std::cout << "teste_par_mais_proximo: ok\n";
    return 0;
}
