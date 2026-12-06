#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace detalhe {

template <typename T, typename Compare>
void intercalar(std::vector<T>& v, std::vector<T>& aux, int lo, int meio, int hi, Compare comp) {
    std::move(v.begin() + lo, v.begin() + hi + 1, aux.begin() + lo);

    int i = lo;
    int j = meio + 1;
    int k = lo;

    while (i <= meio && j <= hi) {
        if (!comp(aux[j], aux[i])) {
            v[k++] = std::move(aux[i++]);
        } else {
            v[k++] = std::move(aux[j++]);
        }
    }

    std::move(aux.begin() + i, aux.begin() + meio + 1, v.begin() + k);
    std::move(aux.begin() + j, aux.begin() + hi + 1, v.begin() + k);
}

}
