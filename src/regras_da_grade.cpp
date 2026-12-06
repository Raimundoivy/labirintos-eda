#include "regras_da_grade.hpp"

#include "labirinto.hpp"

#include <string_view>

namespace {

const Posicao POSICOES[2][2] = {{NO_CANTO, NA_PASSAGEM}, {NA_PASSAGEM, NA_CELULA}};

const char PAREDES[] = {simbolo::PAREDE, '\0'};
const char CELULAS[] = {simbolo::PASSAGEM, simbolo::ENTRADA, simbolo::SAIDA, simbolo::ENTRADA_E_SAIDA, '\0'};
const char PASSAGENS[] = {simbolo::PAREDE, simbolo::PASSAGEM, '\0'};
const char* const PERMITIDOS[] = {PAREDES, PAREDES, CELULAS, PASSAGENS};

const char* const MOTIVOS[] = {"borda sem '#'", "canto entre células sem '#'", "célula com '#'"};

bool simboloDaGrade(char c) {
    return c == simbolo::PAREDE || c == simbolo::PASSAGEM || c == simbolo::ENTRADA ||
           c == simbolo::SAIDA || c == simbolo::ENTRADA_E_SAIDA;
}

}

Posicao posicaoNaGrade(int r, int c, int altura, int largura) {
    const bool borda = r == 0 || r == altura - 1 || c == 0 || c == largura - 1;
    if (borda) {
        return NA_BORDA;
    }
    return POSICOES[r % 2][c % 2];
}

bool aceita(Posicao p, char ch) {
    return std::string_view(PERMITIDOS[p]).find(ch) != std::string_view::npos;
}

std::string motivo(Posicao p, char ch) {
    if (!simboloDaGrade(ch)) {
        return std::string("caractere inválido '") + ch + "'";
    }
    if (p == NA_PASSAGEM) {
        return std::string("marca '") + ch + "' fora de uma célula";
    }
    return MOTIVOS[p];
}
