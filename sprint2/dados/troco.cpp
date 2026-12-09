#include "moedas_loja.hpp"
#include <algorithm>
#include <vector>

using namespace std;

//Dinamica
int trocoPD(const vector<int>& moedas, int valor) {
    // Casos base e entrada invalida
    if (valor < 0) return -1;
    if (valor == 0) return 0;

    int limite = valor + 1;
    vector<int> dp(valor + 1, limite);
    dp[0] = 0;

    // Preenche do menor valor ate o valor alvo
    for (int i = 1; i <= valor; ++i) {
        for (int moeda : moedas) {
            if (moeda > 0 && moeda <= i && dp[i - moeda] < limite) {
                dp[i] = min(dp[i], dp[i - moeda] + 1);
            }
        }
    }

    // Retorna -1 se não se possivel dar troco
    return (dp[valor] > valor) ? -1 : dp[valor];
}

//Guloso
int trocoGuloso(const vector<int>& moedas, int valor) {
    // Casos base e entrada invalida
    if (valor < 0) return -1;
    if (valor == 0) return 0;

    // Ordenar
    vector<int> ord = moedas;
    for (size_t i = 0; i < ord.size(); ++i) {
        for (size_t j = i + 1; j < ord.size(); ++j) {
            if (ord[j] > ord[i]) {
                int tmp = ord[i];
                ord[i] = ord[j];
                ord[j] = tmp;
            }
        }
    }

    // Soma moedas da maior para a menor e abate do restante
    int restante = valor;
    int totalMoedas = 0;

    for (int m : ord) {
        if (m > 0 && restante >= m) {
            int qtd = restante / m;
            totalMoedas += qtd;
            restante -= qtd * m;
        }
    }

    // Retorna -1 se não se possivel dar troco
    return (restante == 0) ? totalMoedas : -1;
}