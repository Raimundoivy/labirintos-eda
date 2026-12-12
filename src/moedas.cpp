<<<<<<< HEAD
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
void reconstruirRota(const Tabela& dp, std::vector<Posicao>& rota) {
    int i = static_cast<int>(dp.size()) - 1;
    int j = static_cast<int>(dp[0].size()) - 1;
    while (i > 0 || j > 0) {
        rota.push_back({i, j});
        if (veioDeCima(dp, i, j)) {
=======
#include "moedas_loja.hpp"

using namespace std;

static int maximo(int a, int b) {
    return (a > b) ? a : b;
}

// Moedas Ingenua -  Tempo: O(2^(L + C)) | Espaco: O(L + C)
int rotaMoedasIngenua(const vector<vector<int>>& grade, int i, int j) {
    int L = static_cast<int>(grade.size());
    if (L == 0) return 0;
    int C = static_cast<int>(grade[0].size());

    if (i >= L || j >= C) return -1000;
    if (i == L - 1 && j == C - 1) return grade[i][j];

    int baixo = rotaMoedasIngenua(grade, i + 1, j);
    int direita = rotaMoedasIngenua(grade, i, j + 1);

    return grade[i][j] + maximo(baixo, direita);
}


// Moedas PD - Tempo: O(L * C) | Espaco: O(L * C)
int rotaMoedasPD(const vector<vector<int>>& grade, vector<Posicao>& rota) {
    rota.clear();
    int L = static_cast<int>(grade.size());
    if (L == 0) return 0;
    int C = static_cast<int>(grade[0].size());

    vector<vector<int>> dp(L, vector<int>(C, 0));
    dp[0][0] = grade[0][0];

    for (int i = 1; i < L; ++i) {
        dp[i][0] = dp[i - 1][0] + grade[i][0];
    }

    for (int j = 1; j < C; ++j) {
        dp[0][j] = dp[0][j - 1] + grade[0][j];
    }

    // Invariante: dp[i][j] guarda a soma maxima de (0,0) ate (i,j)
    for (int i = 1; i < L; ++i) {
        for (int j = 1; j < C; ++j) {
            dp[i][j] = grade[i][j] + maximo(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    // Reconstroi a rota de tras para frente
    int i = L - 1;
    int j = C - 1;
    while (i > 0 || j > 0) {
        rota.push_back({i, j});
        if (i == 0) {
            --j;
        } else if (j == 0) {
            --i;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
>>>>>>> 5429943 (Implementa leitores, benchmark e testes dos modulos)
            --i;
        } else {
            --j;
        }
    }
    rota.push_back({0, 0});
<<<<<<< HEAD
    std::reverse(rota.begin(), rota.end());
}

bool cabe(int moeda, int i) {
    return moeda > 0 && moeda <= i;
}

}

// Moedas ingênua. Complexidade: O(2^(L + C)) de tempo e O(L + C) de espaço.
int rotaMoedasIngenua(const std::vector<std::vector<int>>& grade, int i, int j) {
    if (grade.empty()) return 0;
    const int L = static_cast<int>(grade.size());
    const int C = static_cast<int>(grade[0].size());
    if (i >= L || j >= C) return FORA_DA_GRADE;
    if (i == L - 1 && j == C - 1) return grade[i][j];
    return grade[i][j] + std::max(rotaMoedasIngenua(grade, i + 1, j), rotaMoedasIngenua(grade, i, j + 1));
}

// Moedas PD. Complexidade: O(L * C) de tempo e de espaço.
int rotaMoedasPD(const std::vector<std::vector<int>>& grade, std::vector<Posicao>& rota) {
    rota.clear();
    if (grade.empty()) return 0;
    const Tabela dp = tabelaDeMoedas(grade);
    reconstruirRota(dp, rota);
    return dp.back().back();
}

// Troco PD. Devolve -1 quando não há troco.
// Complexidade: O(valor * n) de tempo e O(valor) de espaço.
int trocoPD(const std::vector<int>& moedas, int valor) {
    if (valor < 0) return -1;
    const int limite = valor + 1;
    std::vector<int> dp(valor + 1, limite);
    dp[0] = 0;
    for (int i = 1; i <= valor; ++i) {
        for (int moeda : moedas) {
            if (cabe(moeda, i)) {
                dp[i] = std::min(dp[i], dp[i - moeda] + 1);
            }
        }
    }
    return dp[valor] > valor ? -1 : dp[valor];
}

// Troco guloso: soma as moedas da maior para a menor. Devolve -1 quando sobra resto.
// Complexidade: O(n log n) de tempo.
int trocoGuloso(const std::vector<int>& moedas, int valor) {
    if (valor < 0) return -1;
    std::vector<int> ord = moedas;
    mergesort(ord, std::greater<int>());
    int restante = valor;
    int total = 0;
    for (int m : ord) {
        if (m > 0) {
            total += restante / m;
            restante %= m;
        }
    }
    return restante == 0 ? total : -1;
}
=======

    // Inverte a rota para ficar de (0,0) ate (L-1, C-1)
    int esq = 0;
    int dir = static_cast<int>(rota.size()) - 1;
    while (esq < dir) {
        Posicao temp = rota[esq];
        rota[esq] = rota[dir];
        rota[dir] = temp;
        ++esq;
        --dir;
    }

    return dp[L - 1][C - 1];
}
>>>>>>> 5429943 (Implementa leitores, benchmark e testes dos modulos)
