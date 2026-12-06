#include "verificacao.hpp"

#include "percurso_dfs.hpp"

namespace {

std::vector<int> cicloPelosPais(const PercursoDfs& p) {
    std::vector<int> ciclo;
    for (int x = p.retornoDe; x != p.retornoPara; x = p.pred[x]) {
        ciclo.push_back(x);
    }
    ciclo.push_back(p.retornoPara);
    return ciclo;
}

int primeiraInalcancavel(const std::vector<char>& visitado) {
    const int n = visitado.size();
    for (int v = 0; v < n; ++v) {
        if (!visitado[v]) {
            return v;
        }
    }
    return -1;
}

}

// Complexidade: O(L * C) de tempo e de espaço.
Verificacao verificar(const Labirinto& lab) {
    const PercursoDfs p = percorrerDfs(lab.grafo, lab.entrada);
    Verificacao r;
    if (p.retornoDe != -1) {
        r.ciclo = cicloPelosPais(p);
    }
    r.inalcancavel = primeiraInalcancavel(p.visitado);
    return r;
}
