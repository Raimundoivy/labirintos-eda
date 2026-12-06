#include "mergesort.hpp"

#include <cassert>
#include <iostream>
#include <string>

namespace {

struct Item {
    int chave;
    std::string etiqueta;
};

void testaMergesortEstavel() {
    std::vector<Item> itens = {{2, "A"}, {1, "B"}, {2, "C"}, {1, "D"}};
    mergesort(itens, [](const Item& a, const Item& b) { return a.chave < b.chave; });
    assert(itens[0].etiqueta == "B" && itens[1].etiqueta == "D");
    assert(itens[2].etiqueta == "A" && itens[3].etiqueta == "C");
}

}

int main() {
    testaMergesortEstavel();
    std::cout << "teste_mergesort: ok\n";
    return 0;
}
