#ifndef UNIONFIND_HPP
#define UNIONFIND_HPP

#include <vector>

class UnionFindIngenuo {
    private:
    std::vector<int> representante;

    public:
    UnionFindIngenuo(int n);
    int findSet(int x);
    bool unionFind(int x, int y);
};

class UnionFindOtimizado {
    private:
    std::vector<int> representante;
    std::vector<int> rank;

    public:
    UnionFindOtimizado(int n);
    int findSet(int x);
    bool unionFind(int x, int y);
};

#endif