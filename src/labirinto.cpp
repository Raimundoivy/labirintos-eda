#include "labirinto.hpp"

// Entrada no canto superior esquerdo e saída no inferior direito:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014. p. 372.
Labirinto::Labirinto(int linhas, int colunas)
    : grafo(linhas, colunas), entrada(0), saida(linhas * colunas - 1) {}
