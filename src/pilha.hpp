#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class Pilha {
private:
    std::vector<T> itens;

public:
    void push(const T& valor) {
        itens.push_back(valor);
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("Pilha vazia");
        }
        itens.pop_back();
    }

    T& top() {
        if (empty()) {
            throw std::out_of_range("Pilha vazia");
        }
        return itens.back();
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("Pilha vazia");
        }
        return itens.back();
    }

    bool empty() const {
        return itens.empty();
    }

    std::size_t size() const {
        return itens.size();
    }
};
