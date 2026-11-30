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

const int MILHAO = 1000000;

void testaPilhaComMilhao() {
    Pilha<int> p;
    for (int i = 0; i < MILHAO; ++i) {
        p.push(i);
    }
    assert(p.top() == MILHAO - 1 && p.size() == MILHAO);
    for (int i = 0; i < MILHAO; ++i) {
        p.pop();
    }
    assert(p.empty());
}

void testaFilaComMilhao() {
    Fila<int> f;
    for (int i = 0; i < MILHAO; ++i) {
        f.enqueue(i);
    }
    assert(f.front() == 0 && f.size() == MILHAO);
    for (int i = 0; i < MILHAO; ++i) {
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
