#include "union_find.hpp"

#include <cassert>
#include <iostream>

namespace {

template <typename UF>
void testaUnioes() {
    UF uf(6);
    const bool separadosNoInicio = uf.findSet(0) != uf.findSet(1);
    const bool uniu01 = uf.unionSet(0, 1);
    const bool uniu12 = uf.unionSet(1, 2);
    const bool uniu34 = uf.unionSet(3, 4);
    const bool juntos02 = uf.findSet(0) == uf.findSet(2);
    const bool separados03 = uf.findSet(0) != uf.findSet(3);
    const bool recusou02 = !uf.unionSet(0, 2);
    const bool uniu24 = uf.unionSet(2, 4);
    const bool juntos03 = uf.findSet(0) == uf.findSet(3);
    const bool separado5 = uf.findSet(5) != uf.findSet(0);
    assert(separadosNoInicio && uniu01 && uniu12 && uniu34);
    assert(juntos02 && separados03 && recusou02);
    assert(uniu24 && juntos03 && separado5);
}

template <typename UF>
void testaCadeiaLonga(int n) {
    UF uf(n);
    int unioes = 0;
    for (int i = 1; i < n; ++i) {
        unioes += uf.unionSet(i - 1, i) ? 1 : 0;
    }
    const bool juntosNasPontas = uf.findSet(0) == uf.findSet(n - 1);
    const bool recusouCiclo = !uf.unionSet(0, n - 1);
    assert(unioes == n - 1);
    assert(juntosNasPontas && recusouCiclo);
}

}

int main() {
    testaUnioes<UnionFindIngenuo>();
    testaUnioes<UnionFindOtimizado>();
    testaCadeiaLonga<UnionFindOtimizado>(2000 * 2000);
    std::cout << "teste_union_find: ok\n";
    return 0;
}
