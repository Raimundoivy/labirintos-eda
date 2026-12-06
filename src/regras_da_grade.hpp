#pragma once

#include <string>

enum Posicao { NA_BORDA, NO_CANTO, NA_CELULA, NA_PASSAGEM };

Posicao posicaoNaGrade(int r, int c, int altura, int largura);
bool aceita(Posicao p, char ch);
std::string motivo(Posicao p, char ch);
