#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Fila {
private:
    std::vector<T> itens;
    std::size_t inicio = 0;
    std::size_t fim = 0;
    std::size_t qtd = 0;

    // Invariante do laço: novo[0..i-1] tem os i primeiros itens da fila, na ordem de saída.
    // Complexidade: Θ(qtd) de tempo.
    void crescer() {
        std::size_t nova_cap = itens.empty() ? 8 : itens.size() * 2;
        std::vector<T> novo(nova_cap);

        for (std::size_t i = 0; i < qtd; ++i) {
            novo[i] = std::move(itens[(inicio + i) % itens.size()]);
        }

        itens = std::move(novo);
        inicio = 0;
        fim = qtd;
    }

    void exigirItem() const {
        if (empty()) {
            throw std::out_of_range("Fila vazia");
        }
    }

public:
    // Complexidade: O(1) amortizado, porque a capacidade dobra a cada crescer().
    void enqueue(const T& valor) {
        if (qtd == itens.size()) {
            crescer();
        }
        itens[fim] = valor;
        fim = (fim + 1) % itens.size();
        ++qtd;
    }

    // Complexidade: O(1).
    void dequeue() {
        exigirItem();
        inicio = (inicio + 1) % itens.size();
        --qtd;
    }

    T& front() {
        exigirItem();
        return itens[inicio];
    }

    bool empty() const {
        return qtd == 0;
    }

    std::size_t size() const {
        return qtd;
    }
};
