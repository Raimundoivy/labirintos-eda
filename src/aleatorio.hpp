#pragma once

#include <cstdint>
#include <random>
#include <utility>
#include <vector>

class Aleatorio {
private:
    std::mt19937 gerador;

public:
    explicit Aleatorio(uint32_t semente) : gerador(semente) {}

    uint32_t proximo(uint32_t n) {
        return gerador() % n;
    }

    // Embaralhamento de Fisher–Yates:
    // CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022.
    // Invariante do laço: lista[0..i-1] guarda os i primeiros elementos já sorteados, que não mudam mais.
    // Complexidade: O(n) de tempo.
    template <typename T>
    void embaralharFY(std::vector<T>& lista) {
        const uint32_t n = static_cast<uint32_t>(lista.size());
        for (uint32_t i = 0; i + 1 < n; ++i) {
            std::swap(lista[i], lista[i + proximo(n - i)]);
        }
    }
};
