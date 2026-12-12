#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <functional>
#include <string>

using namespace std;

struct ResultadoBenchmark {
    string algoritmo;
    int n;
    int execucoes;
    double mediaMs;
    double desvioMs;
};

ResultadoBenchmark rodarBenchmark(
    const string& nome,
    int n,
    int execucoes,
    unsigned int sementeInicial,
    const function<void(unsigned int)>& funcao
);

bool gravarCsv(
    const string& caminho,
    const ResultadoBenchmark& res,
    bool anexar = false
);

#endif