#include "union_find.hpp"

//Union-find ingênuo vindo do hpp
// Invariante do laço: representante[j] = j para todo j < i, e cada um desses elementos é um conjunto.
// Complexidade: Θ(n) de tempo e de espaço.
UnionFindIngenuo :: UnionFindIngenuo(int n) : representante(n) {
    for (int i = 0; i < n; i++) representante[i] = i;
};

// Invariante do laço: x está na mesma árvore do elemento recebido, e cada volta sobe um nível.
// Complexidade: O(n) de tempo, porque sem rank a árvore pode ter altura n - 1.
int UnionFindIngenuo :: findSet(int x) {
    while (representante[x] != x){
        x = representante[x];
    }
    return x;
};

// Complexidade: O(n) de tempo, pelas duas chamadas de findSet.
bool UnionFindIngenuo :: unionFind(int x, int y) {
    int rx = findSet(x);
    int ry = findSet(y);

    if (rx == ry) return false;

    representante[rx] = ry;
    return true;
};

///////////////////////////////////////

// Invariante do laço: representante[j] = j e rank[j] = 1 para todo j < i.
// Complexidade: Θ(n) de tempo e de espaço.
UnionFindOtimizado :: UnionFindOtimizado(int n) : representante(n), rank(n, 1) {
    for (int i = 0; i < n; i++) representante[i] = i;
};

// Invariante da recursão: ao voltar, todo nó do caminho de x até a raiz aponta direto para a raiz.
// Complexidade: O(α(n)) amortizado por operação, com a união por rank.
int UnionFindOtimizado :: findSet(int x){
    if (representante[x] != x) {
        representante[x] = findSet(representante[x]);
    }
    return representante[x];
};

// Invariante: a raiz de rank menor passa a apontar para a de rank maior, e o rank só cresce no empate.
// Complexidade: O(α(n)) amortizado por operação.
bool UnionFindOtimizado :: unionFind(int x, int y) {
    int rx = findSet(x);
    int ry = findSet(y);

    if (rx == ry) return false;

    if (rank[rx] < rank[ry]) {
        representante[rx] = ry; 
    } else if (rank[rx] > rank[ry]){
        representante[ry] = rx;
    } else {
        representante[ry] = rx;
        rank[rx]++;
    }
    return true;
};

