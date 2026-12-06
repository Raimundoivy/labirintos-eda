#include "pilha.hpp"

#include <cassert>
#include <iostream>

namespace {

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

}

int main() {
    testaPilhaComMilhao();
    std::cout << "teste_pilha: ok\n";
    return 0;
}
