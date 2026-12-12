#include "union_find.hpp"
#include <cassert>
#include <chrono>
#include <iostream>

//Teste para lógica de Union-find com os dois tipos vvv

template <typename UF>
void testarLogica(const std::string& nome) {
    UF uf(6);

    assert(uf.findSet(0) != uf.findSet(1));

    assert(uf.unionFind(0, 1) == true);
    assert(uf.unionFind(1, 2) == true);
    assert(uf.unionFind(3, 4) == true);

    assert(uf.findSet(0) == uf.findSet(2));
    assert(uf.findSet(0) != uf.findSet(3));

    assert(uf.unionFind(0, 2) == false);

    assert(uf.unionFind(2, 4) == true);
    assert(uf.findSet(0) == uf.findSet(3));

    assert(uf.findSet(5) != uf.findSet(0));
}

int main() {
    testarLogica<UnionFindIngenuo>("UnionFindIngenuo");
    testarLogica<UnionFindOtimizado>("UnionFindOtimizado");

    std::cout << "teste_union_find: ok\n";
    return 0;
}