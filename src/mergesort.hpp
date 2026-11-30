#pragma once

#include <algorithm>
#include <functional>
#include <vector>

namespace detalhe {

template <typename T, typename Compare>
void mergesort(std::vector<T>& v, int lo, int hi, Compare comp) {
    if (hi <= lo) {
        return;
    }

    int meio = lo + (hi - lo) / 2;
    mergesort(v, lo, meio, comp);
    mergesort(v, meio + 1, hi, comp);

    std::vector<T> aux;
    aux.reserve(hi - lo + 1);

    int i = lo;
    int j = meio + 1;

    while (i <= meio && j <= hi) {
        if (!comp(v[j], v[i])) {
            aux.push_back(v[i++]);
        } else {
            aux.push_back(v[j++]);
        }
    }

    while (i <= meio) {
        aux.push_back(v[i++]);
    }

    while (j <= hi) {
        aux.push_back(v[j++]);
    }

    std::copy(aux.begin(), aux.end(), v.begin() + lo);
}

}

template <typename T, typename Compare = std::less<T>>
void mergesort(std::vector<T>& v, Compare comp = Compare{}) {
    if (!v.empty()) {
        detalhe::mergesort(v, 0, v.size() - 1, comp);
    }
}
