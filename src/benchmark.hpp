#pragma once

#include <ostream>
#include <string>
#include <vector>

struct Medida {
    std::string experimento;
    std::string algoritmo;
    int n;
    double mediaMs;
    double desvioMs;
};

struct Resumo {
    double media;
    double desvio;
};

// Média e desvio-padrão amostral de pelo menos 2 tempos.
// Complexidade: Θ(k) de tempo, com k tempos.
Resumo resumir(const std::vector<double>& tempos);

std::vector<Medida> rodarExperimentos();

void gravarCsv(std::ostream& saida, const std::vector<Medida>& medidas);
