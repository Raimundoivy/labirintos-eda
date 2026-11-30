#pragma once

#include "labirinto.hpp"

#include <vector>

struct Bfs {
    std::vector<int> dist;
    std::vector<int> pred;
};

Bfs bfs(const Labirinto& lab);
std::vector<int> caminhoAte(const Bfs& b, int destino);
int maisDistante(const Bfs& b);
