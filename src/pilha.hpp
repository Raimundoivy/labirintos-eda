#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class Pilha {
private:
    std::vector<T> itens;

    void exigirItem() const {
        if (empty()) {
            throw std::out_of_range("Pilha vazia");
        }
    }

public:
    // Complexidade: O(1) amortizado, pelo push_back do vector.
    void push(const T& valor) {
        itens.push_back(valor);
    }

    // Complexidade: O(1).
    void pop() {
        exigirItem();
        itens.pop_back();
    }

    T& top() {
        exigirItem();
        return itens.back();
    }

    bool empty() const {
        return itens.empty();
    }

    std::size_t size() const {
        return itens.size();
    }
};
