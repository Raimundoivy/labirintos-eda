#ifndef UNIONFIND_HPP
#define UNIONFIND_HPP

#include <vector>

using namespace std;

class UnionFindIngenuo {
    private:
    vector<int> representante;

    public:
    UnionFindIngenuo(int n);
    int findSet(int x);
    bool unionFind(int x, int y);
};

class UnionFindOtimizado {
    private:
    vector<int> representante;
    vector<int> tamanho;

    public:
    UnionFindOtimizado(int n);
    int findSet(int x);
    bool unionFind(int x, int y);
};

#endif