#include "sorteio.hpp"

int sortearNaoVisitada(const Grafo& g, int v, const std::vector<char>& visitado, std::mt19937& gerador) {
    int vizinhas[4];
    const int k = g.vizinhasNaGrade(v, vizinhas);
    int n = 0;
    for (int i = 0; i < k; ++i) {
        if (!visitado[vizinhas[i]]) {
            vizinhas[n++] = vizinhas[i];
        }
    }
    if (n == 0) {
        return -1;
    }
    return vizinhas[gerador() % n];
}
