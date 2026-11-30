#include "desenho.hpp"
#include "labirinto.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

namespace {

using Desenho = std::vector<std::string>;

Labirinto exemplo3x3() {
    Labirinto lab(3, 3);
    const int arestas[][2] = {{0, 1}, {1, 2}, {2, 5}, {3, 4}, {3, 6}, {5, 8}, {6, 7}, {7, 8}};
    for (const auto& a : arestas) {
        lab.grafo.inserirAresta(a[0], a[1]);
    }
    return lab;
}

void testaExemplo3x3() {
    const Desenho esperado = {"#######", "#E    #", "##### #", "#   # #", "# ### #", "#    S#", "#######"};
    assert(desenhar(exemplo3x3()) == esperado);
}

void testaCaminho() {
    Marcas marcas;
    marcas.caminho = {0, 1, 2, 5, 8};
    const Desenho esperado = {"#######", "#E....#", "#####.#", "#   #.#", "# ###.#", "#    S#", "#######"};
    assert(desenhar(exemplo3x3(), marcas) == esperado);
}

void testaMoedasEItens() {
    Marcas marcas;
    marcas.itens = {3};
    marcas.moedas = {6};
    const Desenho d = desenhar(exemplo3x3(), marcas);
    assert(d[3][1] == '*');
    assert(d[5][1] == '$');
}

}

int main() {
    testaExemplo3x3();
    testaCaminho();
    testaMoedasEItens();
    std::cout << "teste_desenho: ok\n";
    return 0;
}
