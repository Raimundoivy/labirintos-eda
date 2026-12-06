#pragma once

#include "labirinto.hpp"

struct Bfs {
    std::vector<int> dist;
    std::vector<int> pred;
};

Bfs bfs(const Labirinto& lab);
