#pragma once

#include <algorithm>
#include <utility>
#include <vector>
#include <functional>

namespace detalhe {

// Invariante do laço: v[lo..k-1] é a intercalação, em ordem, de aux[lo..i-1] e aux[meio+1..j-1],
// cada um desses itens não é maior que os restantes de aux, e no empate o item da metade esquerda vem antes, o que deixa a ordenação estável.
// Complexidade: Θ(hi - lo + 1) de tempo.
template <typename T, typename Compare>
void intercalar(std::vector<T>& v, std::vector<T>& aux, int lo, int meio, int hi, Compare comp) {
    std::move(v.begin() + lo, v.begin() + hi + 1, aux.begin() + lo);

    int i = lo;
    int j = meio + 1;
    int k = lo;

    while (i <= meio && j <= hi) {
        if (comp(aux[j], aux[i])) {
            v[k++] = std::move(aux[j++]);
        } else {
            v[k++] = std::move(aux[i++]);
        }
    }

    std::move(aux.begin() + i, aux.begin() + meio + 1, v.begin() + k);
    std::move(aux.begin() + j, aux.begin() + hi + 1, v.begin() + k);
}

// Invariante da recursão: ao voltar, v[lo..hi] está em ordem e mantém a ordem dos itens iguais.
// Complexidade: T(n) = 2T(n/2) + Θ(n), ou seja, Θ(n lg n) de tempo e Θ(n) de espaço em aux.
template <typename T, typename Compare>
void mergesort(std::vector<T>& v, std::vector<T>& aux, int lo, int hi, Compare comp) {
    if (hi <= lo) {
        return;
    }

    int meio = lo + (hi - lo) / 2;
    mergesort(v, aux, lo, meio, comp);
    mergesort(v, aux, meio + 1, hi, comp);
    intercalar(v, aux, lo, meio, hi, comp);
}

}

// Complexidade: Θ(n lg n) de tempo e Θ(n) de espaço.
template <typename T, typename Compare = std::less<T>>
void mergesort(std::vector<T>& v, Compare comp = Compare{}) {
    if (v.size() > 1) {
        std::vector<T> aux(v.size());
        detalhe::mergesort(v, aux, 0, v.size() - 1, comp);
    }
}
