#ifndef MERGESORT_HPP
#define MERGESORT_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

using namespace std;

template <typename T, typename Compare = less<T>>
void mergesort(vector<T>& v, int lo, int hi, Compare comp = Compare{}) {
    if (hi <= lo) {
        return;
    }

    int meio = lo + (hi - lo) / 2;
    mergesort(v, lo, meio, comp);
    mergesort(v, meio + 1, hi, comp);

    vector<T> aux;
    aux.reserve(static_cast<size_t>(hi - lo + 1));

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

    copy(aux.begin(), aux.end(), v.begin() + lo);
}

template <typename T, typename Compare = less<T>>
void mergesort(vector<T>& v, Compare comp = Compare{}) {
    if (!v.empty()) {
        mergesort(v, 0, static_cast<int>(v.size()) - 1, comp);
    }
}

#endif