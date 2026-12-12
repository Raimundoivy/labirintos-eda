#include "par_mais_proximo.hpp"
#include "mergesort.hpp"

#include <cmath>
#include <limits>

namespace {

const Par SEM_PAR = {-1, -1, std::numeric_limits<double>::infinity()};

double distancia(const Item& p, const Item& q) {
    return std::hypot(p.x - q.x, p.y - q.y);
}

Par melhor(const Par& atual, const Par& novo) {
    return novo.distancia < atual.distancia ? novo : atual;
}

std::vector<int> indices(int n) {
    std::vector<int> ids(n);
    for (int i = 0; i < n; ++i) {
        ids[i] = i;
    }
    return ids;
}

// Invariante do laço: melhor guarda o par mais próximo entre ids[lo..i] e todos os outros de ids[lo..hi).
// Complexidade: Θ(k²) de tempo, com k = hi - lo.
Par forcaBruta(const std::vector<Item>& itens, const std::vector<int>& ids, int lo, int hi) {
    Par r = SEM_PAR;
    for (int i = lo; i < hi; ++i) {
        for (int j = i + 1; j < hi; ++j) {
            r = melhor(r, {ids[i], ids[j], distancia(itens[ids[i]], itens[ids[j]])});
        }
    }
    return r;
}

class Busca {
public:
    explicit Busca(const std::vector<Item>& itens);

    Par resolver(int lo, int hi);

private:
    void dividir(int lo, int meio, int hi);
    int faixa(int lo, int hi, double xMeio, double d);
    Par naFaixa(int lo, int fim, Par atual) const;

    const std::vector<Item>& itens_;
    std::vector<int> porX_;
    std::vector<int> posicaoEmX_;
    std::vector<int> porY_;
    std::vector<int> aux_;
};

Busca::Busca(const std::vector<Item>& itens)
    : itens_(itens), porX_(indices(itens.size())), posicaoEmX_(itens.size()), porY_(indices(itens.size())), aux_(itens.size()) {
    mergesort(porX_, [&itens](int a, int b) { return itens[a].x < itens[b].x; });
    for (int k = 0; k < static_cast<int>(porX_.size()); ++k) {
        posicaoEmX_[porX_[k]] = k;
    }
    mergesort(porY_, [&itens](int a, int b) { return itens[a].y < itens[b].y; });
}

// Divisão de Q em QL e QR:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014.
// Invariante do laço: aux_[lo..e) e aux_[meio..d) guardam, em ordem de y, os itens já vistos de porY_[lo..hi)
// com posição em x antes e depois de meio.
// Complexidade: Θ(hi - lo) de tempo.
void Busca::dividir(int lo, int meio, int hi) {
    int e = lo;
    int d = meio;
    for (int k = lo; k < hi; ++k) {
        const int id = porY_[k];
        aux_[posicaoEmX_[id] < meio ? e++ : d++] = id;
    }
    std::copy(aux_.begin() + lo, aux_.begin() + hi, porY_.begin() + lo);
}

// Invariante do laço: aux_[lo..fim) guarda, em ordem de y, os itens já vistos de porY_[lo..hi) a menos de d da reta x = xMeio.
// Complexidade: Θ(hi - lo) de tempo.
int Busca::faixa(int lo, int hi, double xMeio, double d) {
    int fim = lo;
    for (int k = lo; k < hi; ++k) {
        if (std::abs(itens_[porY_[k]].x - xMeio) < d) {
            aux_[fim++] = porY_[k];
        }
    }
    return fim;
}

// Comparação na faixa até a diferença de y passar de δ:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014.
// Invariante do laço: atual é o par mais próximo entre o par das metades e os pares de aux_[lo..i] já comparados.
// Complexidade: Θ(fim - lo) de tempo, porque cada item da faixa se compara com no máximo 7 seguintes.
Par Busca::naFaixa(int lo, int fim, Par atual) const {
    for (int i = lo; i < fim; ++i) {
        for (int j = i + 1; j < fim && itens_[aux_[j]].y - itens_[aux_[i]].y < atual.distancia; ++j) {
            atual = melhor(atual, {aux_[i], aux_[j], distancia(itens_[aux_[i]], itens_[aux_[j]])});
        }
    }
    return atual;
}

// Invariante da recursão: na entrada e na saída, porY_[lo..hi) tem os itens de porX_[lo..hi) em ordem de y,
// e o retorno é o par mais próximo entre eles.
// Complexidade: T(k) = 2T(k/2) + Θ(k), com k = hi - lo.
Par Busca::resolver(int lo, int hi) {
    if (hi - lo <= 3) {
        return forcaBruta(itens_, porX_, lo, hi);
    }
    const int meio = lo + (hi - lo) / 2;
    const double xMeio = itens_[porX_[meio]].x;
    dividir(lo, meio, hi);
    const Par d = melhor(resolver(lo, meio), resolver(meio, hi));
    detalhe::intercalar(porY_, aux_, lo, meio - 1, hi - 1, [this](int a, int b) { return itens_[a].y < itens_[b].y; });
    return naFaixa(lo, faixa(lo, hi, xMeio, d.distancia), d);
}

}

Par parForcaBruta(const std::vector<Item>& itens) {
    const int n = itens.size();
    return forcaBruta(itens, indices(n), 0, n);
}

Par parMaisProximo(const std::vector<Item>& itens) {
    Busca busca(itens);
    return busca.resolver(0, itens.size());
}
