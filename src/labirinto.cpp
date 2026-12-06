#include "labirinto.hpp"

#include "desenho.hpp"
#include "erro_arquivo.hpp"
#include "leitura.hpp"

#include <fstream>

// Entrada no canto superior esquerdo e saída no inferior direito:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014. p. 372.
Labirinto::Labirinto(int linhas, int colunas)
    : grafo(linhas, colunas), entrada(0), saida(linhas * colunas - 1) {}

Labirinto carregarLabirinto(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        throw ErroArquivo(0, "não foi possível abrir o arquivo");
    }
    return lerLabirinto(arquivo);
}

void salvarLabirinto(const std::string& caminho, const Labirinto& lab) {
    std::ofstream arquivo(caminho);
    if (!arquivo) {
        throw ErroArquivo(0, "não foi possível criar o arquivo");
    }
    arquivo << lab.grafo.linhas() << ' ' << lab.grafo.colunas() << '\n';
    imprimir(arquivo, desenhar(lab));
}
