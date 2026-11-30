#pragma once

#include <algorithm>
#include <functional>
#include <vector>

namespace detalhe {

template <typename T, typename Compare>
void mergesort(std::vector<T>& v, std::vector<T>& aux, int lo, int hi, Compare comp) {
    if (hi <= lo) {
        return;
    }

    int meio = lo + (hi - lo) / 2;
    mergesort(v, aux, lo, meio, comp);
    mergesort(v, aux, meio + 1, hi, comp);

    std::copy(v.begin() + lo, v.begin() + hi + 1, aux.begin() + lo);

    int i = lo;
    int j = meio + 1;
    int k = lo;

    while (i <= meio && j <= hi) {
        if (!comp(aux[j], aux[i])) {
            v[k++] = aux[i++];
        } else {
            v[k++] = aux[j++];
        }
    }

    while (i <= meio) {
        v[k++] = aux[i++];
    }

    while (j <= hi) {
        v[k++] = aux[j++];
    }
}

}

template <typename T, typename Compare = std::less<T>>
void mergesort(std::vector<T>& v, Compare comp = Compare{}) {
    if (!v.empty()) {
        std::vector<T> aux(v);
        detalhe::mergesort(v, aux, 0, v.size() - 1, comp);
    }
}
