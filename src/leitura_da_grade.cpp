#include "leitura_da_grade.hpp"

#include "erro_arquivo.hpp"

// Invariante do laço da grade: as linhas 0 a r-1 estão validadas,
// e as passagens dessas linhas já são arestas do grafo.
// Complexidade: O(L * C) de tempo.
void lerGrade(Linhas& linhas, LeitorDeSimbolos& simbolos) {
    const int altura = simbolos.altura();
    const int largura = simbolos.largura();
    for (int r = 0; r < altura; ++r) {
        if (!linhas.proxima()) {
            throw ErroArquivo(linhas.numero() + 1, "a grade tem " + std::to_string(r) + " linhas, e o cabeçalho pede " +
                                                       std::to_string(altura));
        }
        const std::string& texto = linhas.texto();
        if (static_cast<int>(texto.size()) != largura) {
            throw ErroArquivo(linhas.numero(), "a linha tem " + std::to_string(texto.size()) +
                                                   " caracteres, e o cabeçalho pede " + std::to_string(largura));
        }
        for (int c = 0; c < largura; ++c) {
            simbolos.ler(r, c, texto[c], linhas.numero());
        }
    }
}
