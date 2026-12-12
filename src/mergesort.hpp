#ifndef MERGESORT_HPP
#define MERGESORT_HPP

#include <vector>

using namespace std;

// Comparador
template <typename T>
struct MenorPadrao {
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

// referencias base: https://blog.ycshao.com/2012/01/17/c-implementation-of-merge-sort/
// e https://stackoverflow.com/questions/49534791/how-to-add-a-comparator-to-a-custom-sort-function
//Mergesort com comparador
template <typename T, typename Compare = MenorPadrao<T>>
void merge(vector<T>& arr, int left, int mid, int right, const Compare& comp = Compare{}) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<T> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; ++j) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        if (comp(R[j], L[i])) {
            arr[k++] = R[j++];
        } else {
            arr[k++] = L[i++];
        }
    }

    while (i < n1) {
        arr[k++] = L[i++];
    }

    while (j < n2) {
        arr[k++] = R[j++];
    }
}

template <typename T, typename Compare = MenorPadrao<T>>
void mergeSort(vector<T>& arr, int left, int right, const Compare& comp = Compare{}) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, comp);
    mergeSort(arr, mid + 1, right, comp);
    merge(arr, left, mid, right, comp);
}

#endif