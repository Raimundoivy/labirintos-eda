#include "moedas.hpp"
#include "mergesort.hpp"

namespace {

const int FORA_DA_GRADE = -1000;

using Tabela = std::vector<std::vector<int>>;

int melhorAnterior(const Tabela& dp, int i, int j) {
    if (i == 0 && j == 0) return 0;
    const int cima = i > 0 ? dp[i - 1][j] : FORA_DA_GRADE;
    const int esquerda = j > 0 ? dp[i][j - 1] : FORA_DA_GRADE;
    return std::max(cima, esquerda);
}

// Invariante do laço: dp[i][j] guarda a soma máxima de (0,0) até (i,j).
// Complexidade: O(L * C) de tempo e de espaço.
Tabela tabelaDeMoedas(const Tabela& grade) {
    const int L = static_cast<int>(grade.size());
    const int C = static_cast<int>(grade[0].size());
    Tabela dp(L, std::vector<int>(C));
    for (int i = 0; i < L; ++i) {
        for (int j = 0; j < C; ++j) {
            dp[i][j] = grade[i][j] + melhorAnterior(dp, i, j);
        }
    }
    return dp;
}

bool veioDeCima(const Tabela& dp, int i, int j) {
    return j == 0 || (i > 0 && dp[i - 1][j] > dp[i][j - 1]);
}

// Reconstrói a rota de trás para a frente e depois a inverte.
// Complexidade: O(L + C) de tempo.
// Invariante do laço: rota guarda as células do caminho ótimo depois de (i, j), de trás para a frente,
// e a soma ótima de (0,0) até (i, j) é dp[i][j].
void reconstruirRota(const Tabela& dp, std::vector<Posicao>& rota) {
    int i = static_cast<int>(dp.size()) - 1;
    int j = static_cast<int>(dp[0].size()) - 1;
    while (i > 0 || j > 0) {
        rota.push_back({i, j});
        if (veioDeCima(dp, i, j)) {
            --i;
        } else {
            --j;
        }
    }
    rota.push_back({0, 0});
    std::reverse(rota.begin(), rota.end());
}

}

// Moedas ingênua. Complexidade: O(2^(L + C)) de tempo e O(L + C) de espaço.
int rotaMoedasIngenua(const std::vector<std::vector<int>>& grade, int i, int j) {
    const int L = static_cast<int>(grade.size());
    const int C = static_cast<int>(grade[0].size());
    if (i >= L || j >= C) return FORA_DA_GRADE;
    if (i == L - 1 && j == C - 1) return grade[i][j];
    return grade[i][j] + std::max(rotaMoedasIngenua(grade, i + 1, j), rotaMoedasIngenua(grade, i, j + 1));
}

// Moedas PD. Complexidade: O(L * C) de tempo e de espaço.
int rotaMoedasPD(const std::vector<std::vector<int>>& grade, std::vector<Posicao>& rota) {
    rota.clear();
    const Tabela dp = tabelaDeMoedas(grade);
    reconstruirRota(dp, rota);
    return dp.back().back();
}

// Troco PD. Devolve -1 quando não há troco.
// Complexidade: O(valor * n) de tempo e O(valor) de espaço.
// Invariante do laço: no início da volta i, dp[v] é o menor número de moedas que formam v,
// para todo 0 <= v < i (ou limite, se v não pode ser formado).
int trocoPD(const std::vector<int>& moedas, int valor) {
    const int limite = valor + 1;
    std::vector<int> dp(valor + 1, limite);
    dp[0] = 0;
    for (int i = 1; i <= valor; ++i) {
        for (int moeda : moedas) {
            if (moeda <= i) {
                dp[i] = std::min(dp[i], dp[i - moeda] + 1);
            }
        }
    }
    return dp[valor] > valor ? -1 : dp[valor];
}

// Troco guloso: soma as moedas da maior para a menor. Devolve -1 quando sobra resto.
// Complexidade: O(n log n) de tempo.
// Invariante do laço: valor = (soma das moedas já escolhidas) + restante, e total conta as moedas escolhidas.
int trocoGuloso(const std::vector<int>& moedas, int valor) {
    std::vector<int> ord = moedas;
    mergesort(ord, std::greater<int>());
    int restante = valor;
    int total = 0;
    for (int m : ord) {
        total += restante / m;
        restante %= m;
    }
    return restante == 0 ? total : -1;
}
