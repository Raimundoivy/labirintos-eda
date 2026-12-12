#include "aleatorio.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

void testarReprodutibilidade() {
    Aleatorio rng1(42);
    Aleatorio rng2(42);

    // Mesma semente vai gerar a mesma sequencia
    for (int i = 0; i < 100; i++) {
        assert(rng1.proximo(1000) == rng2.proximo(1000));
    }

    std::vector<int> v1 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> v2 = v1;

    rng1.embaralharFY(v1);
    rng2.embaralharFY(v2);

    assert(v1 == v2);
}

void testarIntervalo() {
    Aleatorio rng(12345);
    uint32_t limite = 17;

    for (int i = 0; i < 1000; i++) {
        uint32_t valor = rng.proximo(limite);
        assert(valor < limite);
    }

    // n = 1 deve sempre retornar 0
    for (int i = 0; i < 20; i++) {
        assert(rng.proximo(1) == 0);
    }
}

void testarTrocar() {
    Aleatorio rng(7);

    int a = 10, b = 20;
    rng.trocar(a, b);
    assert(a == 20 && b == 10);

    std::string s1 = "EDA", s2 = "Labirinto";
    rng.trocar(s1, s2);
    assert(s1 == "Labirinto" && s2 == "EDA");
}

void testarFisherYates() {
    Aleatorio rng(2026);

    // vetor vazio e com 1 elemento
    std::vector<int> vazio;
    rng.embaralharFY(vazio);
    assert(vazio.empty());

    std::vector<int> unico = {99};
    rng.embaralharFY(unico);
    assert(unico.size() == 1 && unico[0] == 99);

    // Verifica se e uma permutacao valida (nenhum elemento perdido ou duplicado)
    const int N = 50;
    std::vector<int> original(N);
    for (int i = 0; i < N; i++) {
        original[i] = i;
    }

    std::vector<int> embaralhado = original;
    rng.embaralharFY(embaralhado);

    assert(embaralhado.size() == original.size());

    std::vector<int> contagem(N, 0);
    for (int x : embaralhado) {
        assert(x >= 0 && x < N);
        contagem[x]++;
    }
    for (int i = 0; i < N; i++) {
        assert(contagem[i] == 1);
    }

    // o vetor embaralhado nao deve continuar identico
    assert(embaralhado != original);
}

int main() {
    testarReprodutibilidade();
    testarIntervalo();
    testarTrocar();
    testarFisherYates();

    std::cout << "teste_aleatorio: ok\n";
    return 0;
}