#ifndef ALEATORIO_HPP
#define ALEATORIO_HPP

#include <random>
#include <vector>
#include <cstdint>

class Aleatorio {
    private:
    std::mt19937 rng;

    public:
    Aleatorio(uint32_t semente) : rng(semente) {};

    uint32_t proximo(uint32_t n) {
        return rng() % n;
    }

    template <typename T>
    void trocar(T &x, T &y){
        T temp = x;
        x = y;
        y = temp;
    };

    template <typename T>
    void embaralharFY(std::vector<T> &lista){
        for (int i = static_cast<int>(lista.size()) - 1; i > 0; i--) {
            uint32_t j = proximo(static_cast<uint32_t>(i + 1));
            trocar(lista[i], lista[j]);
        }
    };

};

#endif