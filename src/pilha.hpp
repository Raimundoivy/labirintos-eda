#pragma once

#include <vector>

template <typename T>
class Pilha {
private:
    std::vector<T> itens;

public:
    // Complexidade: O(1) amortizado, pelo push_back do vector.
    void push(const T& valor) {
        itens.push_back(valor);
    }

    // Complexidade: O(1).
    void pop() {
        itens.pop_back();
    }

    T& top() {
        return itens.back();
    }

    bool empty() const {
        return itens.empty();
    }
};
