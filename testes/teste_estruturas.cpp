#include "fila.hpp"
#include "mergesort.hpp"
#include "pilha.hpp"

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

const std::size_t MILHAO = 1000000;

void testaPilhaComMilhao() {
    Pilha<std::size_t> p;
    for (std::size_t i = 0; i < MILHAO; ++i) {
        p.push(i);
    }
    assert(p.top() == MILHAO - 1 && p.size() == MILHAO);
    for (std::size_t i = 0; i < MILHAO; ++i) {
        p.pop();
    }
    assert(p.empty());
}

void testaFilaComMilhao() {
    Fila<std::size_t> f;
    for (std::size_t i = 0; i < MILHAO; ++i) {
        f.enqueue(i);
    }
    assert(f.front() == 0 && f.size() == MILHAO);
    for (std::size_t i = 0; i < MILHAO; ++i) {
        f.dequeue();
    }
    assert(f.empty());
}

}

int main() {
    testaMergesortEstavel();
    testaPilhaComMilhao();
    testaFilaComMilhao();
    std::cout << "teste_estruturas: ok\n";
    return 0;
}
