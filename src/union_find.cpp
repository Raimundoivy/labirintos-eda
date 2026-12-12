#include "union_find.hpp"

//Union-find ingênuo vindo do hpp
UnionFindIngenuo :: UnionFindIngenuo(int n) : representante(n) {
    for (int i = 0; i < n; i++) representante[i] = i;
};

int UnionFindIngenuo :: findSet(int x) {
    while (representante[x] != x){
        x = representante[x];
    }
    return x;
};

bool UnionFindIngenuo :: unionFind(int x, int y) {
    int rx = findSet(x);
    int ry = findSet(y);

    if (rx == ry) return false;

    representante[rx] = ry;
    return true;
};

///////////////////////////////////////

UnionFindOtimizado :: UnionFindOtimizado(int n) : representante(n), tamanho(n, 1) {
    for (int i = 0; i < n; i++) representante[i] = i;
};

int UnionFindOtimizado :: findSet(int x){
    if (representante[x] != x) {
        representante[x] = findSet(representante[x]);
    }
    return representante[x];
};

bool UnionFindOtimizado :: unionFind(int x, int y) {
    int rx = findSet(x);
    int ry = findSet(y);

    if (rx == ry) return false;

    if (tamanho[rx] < tamanho[ry]) {
        representante[rx] = ry;      
        tamanho[ry] += tamanho[rx];  
    } else {
        representante[ry] = rx;      
        tamanho[rx] += tamanho[ry];  
    }
    return true;
};

