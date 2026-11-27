#ifndef PILHA_HPP
#define PILHA_HPP

#include <cstddef>
#include <stdexcept>
#include <vector>

using namespace std;

template <typename T>
class Pilha {
private:
    vector<T> itens;

public:
    void push(const T& valor) {
        itens.push_back(valor);
    }

    void pop() {
        if (empty()) {
            throw out_of_range("Pilha vazia");
        }
        itens.pop_back();
    }

    T& top() {
        if (empty()) {
            throw out_of_range("Pilha vazia");
        }
        return itens.back();
    }

    const T& top() const {
        if (empty()) {
            throw out_of_range("Pilha vazia");
        }
        return itens.back();
    }

    bool empty() const {
        return itens.empty();
    }

    size_t size() const {
        return itens.size();
    }
};

#endif