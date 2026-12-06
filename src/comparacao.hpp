#pragma once

#include "labirinto.hpp"

struct Medidas {
    double caminhoMedio = 0;
    double becosMedios = 0;
};

using Gerador = Labirinto (*)(int linhas, int colunas, unsigned semente);

int becosSemSaida(const Grafo& g);
int passosDeEaS(const Labirinto& lab);
Medidas medir(Gerador gerar, int linhas, int colunas, int sementes);
