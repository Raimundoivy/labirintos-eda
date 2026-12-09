#include "../dados/moedas_loja.hpp"
#include <iostream>
#include <random>
#include <vector>
using namespace std;

// --- Declaracao antecipada ---
void imprimirTroco(const string& rotulo, int resPD, int resGuloso);

// --- Testa trocoPD e trocoGuloso ---
void testarTroco() {
    cout << "=== TROCO ===\n";

    vector<int> comuns = {1, 5, 10, 25};
    imprimirTroco("Comuns (37)", trocoPD(comuns, 37), trocoGuloso(comuns, 37));

    vector<int> contra = {1, 3, 4};
    imprimirTroco("Contraexemplo (6)", trocoPD(contra, 6), trocoGuloso(contra, 6));

    vector<int> imp = {2, 4};
    imprimirTroco("Impossivel (5)", trocoPD(imp, 5), trocoGuloso(imp, 5));
}

// --- Testa rotaMoedasIngenua e rotaMoedasPD ---
void testarMoedas() {
    cout << "\n=== MOEDAS ===\n";

    vector<vector<int>> grade = {
        {1, 2, 0},
        {3, 4, 1},
        {0, 2, 5}
    };

    vector<Posicao> rota;
    cout << "Ingenua: " << rotaMoedasIngenua(grade) << "\n";
    cout << "PD:      " << rotaMoedasPD(grade, rota) << "\n";
    cout << "Passos:  " << rota.size() << "\n";
}

// --- Formata saida do troco ("impossivel" quando < 0) ---
void imprimirTroco(const string& rotulo, int resPD, int resGuloso) {
    cout << rotulo << " -> PD: ";
    if (resPD < 0) {
        cout << "impossivel";
    } else {
        cout << resPD;
    }
    cout << " | Guloso: " << resGuloso << "\n";
}

// --- Testa 50 grades aleatorias comparando ingenua e PD ---
void testar50GradesAleatorias() {
    cout << "\n=== 50 GRADES ALEATORIAS ===\n";

    mt19937 rng(42);
    uniform_int_distribution<int> distMoeda(0, 9);

    int linhas = 4;
    int colunas = 4;
    int iguais = 0;

    for (int t = 0; t < 50; ++t) {
        vector<vector<int>> grade(linhas, vector<int>(colunas, 0));
        for (int i = 0; i < linhas; ++i) {
            for (int j = 0; j < colunas; ++j) {
                grade[i][j] = distMoeda(rng);
            }
        }

        vector<Posicao> rota;
        int rIng = rotaMoedasIngenua(grade);
        int rPD = rotaMoedasPD(grade, rota);

        if (rIng == rPD) {
            ++iguais;
        } else {
            cout << "Diferenca na grade " << t
                 << " | Ingenua: " << rIng << " | PD: " << rPD << "\n";
        }
    }

    cout << "Grades iguais: " << iguais << " / 50\n";
}

// --- Execucao ---
int main() {
    testarTroco();
    testarMoedas();
    testar50GradesAleatorias();
    return 0;
}