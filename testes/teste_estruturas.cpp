#include "fila.hpp"
#include "mergesort.hpp"
#include "pilha.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Item {
    int chave;
    std::string etiqueta;
};

void testaMergesort() {
    std::vector<int> v = {5, 2, 8, 1, 4};
    mergesort(v);
    assert((v == std::vector<int>{1, 2, 4, 5, 8}));
}

void testaMergesortEstavel() {
    std::vector<Item> itens = {{2, "A"}, {1, "B"}, {2, "C"}, {1, "D"}};
    mergesort(itens, [](const Item& a, const Item& b) { return a.chave < b.chave; });
    assert(itens[0].etiqueta == "B" && itens[1].etiqueta == "D");
    assert(itens[2].etiqueta == "A" && itens[3].etiqueta == "C");
}

void testaPilha() {
    Pilha<int> p;
    p.push(10);
    p.push(20);
    assert(p.top() == 20 && p.size() == 2);
    p.pop();
    p.pop();
    assert(p.empty());
}

void testaFila() {
    Fila<int> f;
    f.enqueue(10);
    f.enqueue(20);
    assert(f.front() == 10 && f.size() == 2);
    f.dequeue();
    f.dequeue();
    assert(f.empty());
}

const int MILHAO = 1000000;

void testaPilhaComMilhao() {
    Pilha<int> p;
    for (int i = 0; i < MILHAO; ++i) {
        p.push(i);
    }
    assert(p.top() == MILHAO - 1);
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
    assert(f.front() == 0);
    for (int i = 0; i < MILHAO; ++i) {
        f.dequeue();
    }
    assert(f.empty());
}

}

int main() {
    testaMergesort();
    testaMergesortEstavel();
    testaPilha();
    testaFila();
    testaPilhaComMilhao();
    testaFilaComMilhao();
    std::cout << "teste_estruturas: ok\n";
    return 0;
}
