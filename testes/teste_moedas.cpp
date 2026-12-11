#include "moedas.hpp"

#include <cassert>
#include <iostream>
#include <random>

namespace {

struct Troco {
    int pd;
    int guloso;
};

Troco troco(const std::vector<int>& moedas, int valor) {
    return {trocoPD(moedas, valor), trocoGuloso(moedas, valor)};
}

void testaTroco() {
    const Troco comuns = troco({1, 5, 10, 25}, 37);
    assert(comuns.pd == 4 && comuns.guloso == 4);
    const Troco contra = troco({1, 3, 4}, 6);
    assert(contra.pd == 2 && contra.guloso == 3);
    const Troco impossivel = troco({2, 4}, 5);
    assert(impossivel.pd == -1 && impossivel.guloso == -1);
    const Troco zero = troco({1, 5, 10, 25}, 0);
    assert(zero.pd == 0 && zero.guloso == 0);
}

void testaGrade3x3() {
    const std::vector<std::vector<int>> grade = {{1, 2, 0}, {3, 4, 1}, {0, 2, 5}};
    std::vector<Posicao> rota;
    const int ingenua = rotaMoedasIngenua(grade);
    const int pd = rotaMoedasPD(grade, rota);
    assert(ingenua == 15 && pd == 15);
    assert(rota.size() == 5);
    int soma = 0;
    for (const Posicao& p : rota) {
        soma += grade[p.linha][p.coluna];
    }
    assert(soma == 15);
}

void testa50GradesAleatorias() {
    std::mt19937 gerador(42);
    std::uniform_int_distribution<int> moeda(0, 9);
    for (int t = 0; t < 50; ++t) {
        std::vector<std::vector<int>> grade(4, std::vector<int>(4));
        for (auto& linha : grade) {
            for (int& v : linha) {
                v = moeda(gerador);
            }
        }
        std::vector<Posicao> rota;
        const int ingenua = rotaMoedasIngenua(grade);
        const int pd = rotaMoedasPD(grade, rota);
        assert(ingenua == pd);
    }
}

}

int main() {
    testaTroco();
    testaGrade3x3();
    testa50GradesAleatorias();
    std::cout << "teste_moedas: ok\n";
    return 0;
}
