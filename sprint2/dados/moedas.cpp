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
            --i;
        } else {
            --j;
        }
    }
    rota.push_back({0, 0});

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