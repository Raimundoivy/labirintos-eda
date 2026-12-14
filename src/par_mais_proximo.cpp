#include "par_mais_proximo.hpp"
#include "mergesort.hpp"

#include <cmath>
#include <limits>

namespace {

const Par SEM_PAR = {-1, -1, std::numeric_limits<double>::max()};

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

// Ordem por x e, no empate, pelo índice. Como dois itens nunca empatam, a divisão de porY bate com a de porX.
bool antesEmX(const std::vector<Item>& itens, int a, int b) {
    if (itens[a].x == itens[b].x) {
        return a < b;
    }
    return itens[a].x < itens[b].x;
}

// Invariante do laço: r é o par mais próximo entre ids[0..i] e todos os outros de ids.
// Complexidade: Θ(k²) de tempo, com k = ids.size().
Par forcaBruta(const std::vector<Item>& itens, const std::vector<int>& ids) {
    Par r = SEM_PAR;
    const int k = ids.size();
    for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
            r = melhor(r, {ids[i], ids[j], distancia(itens[ids[i]], itens[ids[j]])});
        }
    }
    return r;
}

// faixa está em ordem de y.
// Invariante do laço: atual é o par mais próximo entre o par recebido e os pares de faixa[0..i] já comparados.
// Complexidade: Θ(k) de tempo, com k = faixa.size(), porque cada item se compara com no máximo 7 seguintes.
Par naFaixa(const std::vector<Item>& itens, const std::vector<int>& faixa, Par atual) {
    const int k = faixa.size();
    for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k && itens[faixa[j]].y - itens[faixa[i]].y < atual.distancia; ++j) {
            atual = melhor(atual, {faixa[i], faixa[j], distancia(itens[faixa[i]], itens[faixa[j]])});
        }
    }
    return atual;
}

// porX e porY têm os mesmos itens, porX em ordem de x e porY em ordem de y.
// Invariante da recursão: o retorno é o par mais próximo entre os itens de porX.
// Complexidade: T(n) = 2T(n/2) + Θ(n), ou seja, Θ(n lg n) de tempo.
Par resolver(const std::vector<Item>& itens, const std::vector<int>& porX, const std::vector<int>& porY) {
    const int n = porX.size();
    if (n <= 3) {
        return forcaBruta(itens, porX);
    }

    const int meio = n / 2;
    const int idMeio = porX[meio];

    const std::vector<int> esqX(porX.begin(), porX.begin() + meio);
    const std::vector<int> dirX(porX.begin() + meio, porX.end());

    // Invariante do laço: esqY e dirY guardam, em ordem de y, os itens já vistos de porY que estão em esqX e em dirX.
    std::vector<int> esqY;
    std::vector<int> dirY;
    for (int id : porY) {
        if (antesEmX(itens, id, idMeio)) {
            esqY.push_back(id);
        } else {
            dirY.push_back(id);
        }
    }

    const Par d = melhor(resolver(itens, esqX, esqY), resolver(itens, dirX, dirY));

    // Invariante do laço: faixa guarda, em ordem de y, os itens já vistos de porY a menos de d da reta x = xMeio.
    const double xMeio = itens[idMeio].x;
    std::vector<int> faixa;
    for (int id : porY) {
        if (std::abs(itens[id].x - xMeio) < d.distancia) {
            faixa.push_back(id);
        }
    }

    return naFaixa(itens, faixa, d);
}

}

Par parForcaBruta(const std::vector<Item>& itens) {
    return forcaBruta(itens, indices(itens.size()));
}

Par parMaisProximo(const std::vector<Item>& itens) {
    std::vector<int> porX = indices(itens.size());
    std::vector<int> porY = indices(itens.size());
    mergesort(porX, [&itens](int a, int b) { return antesEmX(itens, a, b); });
    mergesort(porY, [&itens](int a, int b) { return itens[a].y < itens[b].y; });
    return resolver(itens, porX, porY);
}