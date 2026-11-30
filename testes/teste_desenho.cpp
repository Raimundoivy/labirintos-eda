#include "desenho.hpp"
#include "labirinto.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

namespace {

using Desenho = std::vector<std::string>;

Labirinto exemplo3x3() {
    return carregarLabirinto("dados/exemplo_3x3.txt");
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
