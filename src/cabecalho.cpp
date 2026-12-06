#include "cabecalho.hpp"

#include "erro_arquivo.hpp"

#include <sstream>

Labirinto lerCabecalho(Linhas& linhas) {
    if (!linhas.proxima()) {
        throw ErroArquivo(0, "o arquivo está vazio");
    }
    std::istringstream cabecalho(linhas.texto());
    long long L = 0;
    long long C = 0;
    if (!(cabecalho >> L >> C)) {
        throw ErroArquivo(1, "o cabeçalho precisa ter dois inteiros, L e C");
    }
    std::string resto;
    if (cabecalho >> resto) {
        throw ErroArquivo(1, "texto a mais no cabeçalho: " + resto);
    }
    if (!dimensoesValidas(L, C)) {
        throw ErroArquivo(1, "L e C precisam ser maiores que zero, com até " + std::to_string(MAX_VERTICES) + " células");
    }
    return Labirinto(L, C);
}
