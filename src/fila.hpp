#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class Fila {
private:
    std::vector<T> itens;
    std::size_t inicio = 0;
    std::size_t fim = 0;
    std::size_t qtd = 0;

    void crescer() {
        std::size_t nova_cap = itens.empty() ? 8 : itens.size() * 2;
        std::vector<T> novo(nova_cap);

        for (std::size_t i = 0; i < qtd; ++i) {
            novo[i] = itens[(inicio + i) % itens.size()];
        }

        itens = novo;
        inicio = 0;
        fim = qtd;
    }

public:
    explicit Fila(std::size_t capacidade = 8)
        : itens(capacidade == 0 ? 8 : capacidade) {}

    void enqueue(const T& valor) {
        if (qtd == itens.size()) {
            crescer();
        }
        itens[fim] = valor;
        fim = (fim + 1) % itens.size();
        ++qtd;
    }

    void dequeue() {
        if (empty()) {
            throw std::out_of_range("Fila vazia");
        }
        inicio = (inicio + 1) % itens.size();
        --qtd;
    }

    T& front() {
        if (empty()) {
            throw std::out_of_range("Fila vazia");
        }
        return itens[inicio];
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("Fila vazia");
        }
        return itens[inicio];
    }

    bool empty() const {
        return qtd == 0;
    }

    std::size_t size() const {
        return qtd;
    }
};
