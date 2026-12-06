#include "fila.hpp"

#include <cassert>
#include <iostream>

namespace {

const int MILHAO = 1000000;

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
    testaFilaComMilhao();
    std::cout << "teste_fila: ok\n";
    return 0;
}
