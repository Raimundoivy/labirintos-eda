#include "aleatorio.hpp"

#include <cassert>
#include <iostream>

namespace {

void testaMesmaSemente() {
    Aleatorio a(42);
    Aleatorio b(42);
    int iguais = 0;
    for (int i = 0; i < 100; ++i) {
        const uint32_t x = a.proximo(1000);
        const uint32_t y = b.proximo(1000);
        iguais += x == y ? 1 : 0;
    }
    assert(iguais == 100);
    std::vector<int> v1 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> v2 = v1;
    a.embaralharFY(v1);
    b.embaralharFY(v2);
    assert(v1 == v2);
}

void testaIntervalo() {
    Aleatorio a(12345);
    const uint32_t limite = 17;
    for (int i = 0; i < 1000; ++i) {
        const uint32_t valor = a.proximo(limite);
        assert(valor < limite);
    }
    for (int i = 0; i < 20; ++i) {
        const uint32_t valor = a.proximo(1);
        assert(valor == 0);
    }
}

void testaFisherYates() {
    Aleatorio a(2026);
    std::vector<int> vazio;
    a.embaralharFY(vazio);
    assert(vazio.empty());
    std::vector<int> unico = {99};
    a.embaralharFY(unico);
    assert(unico.size() == 1 && unico[0] == 99);
    const int n = 50;
    std::vector<int> original(n);
    for (int i = 0; i < n; ++i) {
        original[i] = i;
    }
    std::vector<int> embaralhado = original;
    a.embaralharFY(embaralhado);
    std::vector<int> contagem(n, 0);
    for (const int x : embaralhado) {
        assert(x >= 0 && x < n);
        ++contagem[x];
    }
    for (int i = 0; i < n; ++i) {
        assert(contagem[i] == 1);
    }
    assert(embaralhado != original);
}

}

int main() {
    testaMesmaSemente();
    testaIntervalo();
    testaFisherYates();
    std::cout << "teste_aleatorio: ok\n";
    return 0;
}
