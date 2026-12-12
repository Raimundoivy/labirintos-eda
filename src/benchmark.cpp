#include "benchmark.hpp"

#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;
using namespace std::chrono;

// Invariante: cada repeticao r em [0, execucoes - 1] mede uma execucao com semente distinta.
// Tempo: O(execucoes * T_funcao) | Espaco: O(execucoes)
ResultadoBenchmark rodarBenchmark(
    const string& nome,
    int n,
    int execucoes,
    unsigned int sementeInicial,
    const function<void(unsigned int)>& funcao
) {
    ResultadoBenchmark res{nome, n, execucoes, 0.0, 0.0};
    if (execucoes <= 0 || static_cast<bool>(funcao) == false) {
        return res;
    }

    vector<double> tempos(static_cast<size_t>(execucoes), 0.0);
    double soma = 0.0;

    for (int r = 0; r < execucoes; ++r) {
        unsigned int semente = sementeInicial + static_cast<unsigned int>(r) * 7919u;
        auto ini = steady_clock::now();
        funcao(semente);
        auto fim = steady_clock::now();

        double ms = duration<double, milli>(fim - ini).count();
        tempos[static_cast<size_t>(r)] = ms;
        soma += ms;
    }

    res.mediaMs = soma / static_cast<double>(execucoes);

    double varSoma = 0.0;
    for (int r = 0; r < execucoes; ++r) {
        double diff = tempos[static_cast<size_t>(r)] - res.mediaMs;
        varSoma += diff * diff;
    }

    res.desvioMs = sqrt(varSoma / static_cast<double>(execucoes));
    return res;
}

// Invariante: escreve o cabecalho apenas se o arquivo ainda nao existir ou estiver vazio.
// Tempo: O(1) | Espaco: O(1)
bool gravarCsv(const string& caminho, const ResultadoBenchmark& res, bool anexar) {
    bool precisaCabecalho = true;
    if (anexar == true) {
        ifstream in(caminho, ios::ate);
        if (in.is_open() == true && in.tellg() > 0) {
            precisaCabecalho = false;
        }
    }

    ios_base::openmode modo = ios::out | (anexar == true ? ios::app : ios::trunc);
    ofstream out(caminho, modo);
    if (out.is_open() == false) {
        return false;
    }

    if (precisaCabecalho == true) {
        out << "algoritmo,n,execucoes,media_ms,desvio_ms\n";
    }

    out << res.algoritmo << ","
        << res.n << ","
        << res.execucoes << ","
        << fixed << setprecision(6) << res.mediaMs << ","
        << fixed << setprecision(6) << res.desvioMs << "\n";

    return out.good();
}