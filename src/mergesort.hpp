#pragma once

#include "intercalacao.hpp"

#include <functional>

namespace detalhe {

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

template <typename T, typename Compare = std::less<T>>
void mergesort(std::vector<T>& v, Compare comp = Compare{}) {
    if (!v.empty()) {
        std::vector<T> aux(v.size());
        detalhe::mergesort(v, aux, 0, v.size() - 1, comp);
    }
}
