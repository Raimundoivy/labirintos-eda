#include "union_find.hpp"

#include <utility>

UnionFindIngenuo::UnionFindIngenuo(int n) : pai(n) {
    for (int i = 0; i < n; ++i) {
        pai[i] = i;
    }
}

// Invariante do laço: x está no caminho do elemento pedido até a raiz da árvore dele.
// Complexidade: O(n) no pior caso, com a árvore numa cadeia.
int UnionFindIngenuo::findSet(int x) {
    while (pai[x] != x) {
        x = pai[x];
    }
    return x;
}

// Complexidade: O(n) no pior caso, pelas duas buscas.
bool UnionFindIngenuo::unionSet(int x, int y) {
    const int rx = findSet(x);
    const int ry = findSet(y);
    if (rx == ry) {
        return false;
    }
    pai[rx] = ry;
    return true;
}

UnionFindOtimizado::UnionFindOtimizado(int n) : pai(n), rank(n) {
    for (int i = 0; i < n; ++i) {
        pai[i] = i;
    }
}

// Compressão de caminho:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022.
// Complexidade: O(lg n) no pior caso, porque a união por rank limita a altura da árvore.
int UnionFindOtimizado::findSet(int x) {
    if (pai[x] != x) {
        pai[x] = findSet(pai[x]);
    }
    return pai[x];
}

// União por rank:
// CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022.
// Complexidade: O(lg n) no pior caso, pelas duas buscas.
bool UnionFindOtimizado::unionSet(int x, int y) {
    int rx = findSet(x);
    int ry = findSet(y);
    if (rx == ry) {
        return false;
    }
    if (rank[rx] > rank[ry]) {
        std::swap(rx, ry);
    }
    pai[rx] = ry;
    if (rank[rx] == rank[ry]) {
        ++rank[ry];
    }
    return true;
}
