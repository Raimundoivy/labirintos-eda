#pragma once

#include <vector>

class UnionFindIngenuo {
private:
    std::vector<int> pai;

public:
    explicit UnionFindIngenuo(int n);
    int findSet(int x);
    bool unionSet(int x, int y);
};

class UnionFindOtimizado {
private:
    std::vector<int> pai;
    std::vector<int> rank;

public:
    explicit UnionFindOtimizado(int n);
    int findSet(int x);
    bool unionSet(int x, int y);
};
