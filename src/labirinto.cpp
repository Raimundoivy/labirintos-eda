#include "labirinto.hpp"

#include "desenho.hpp"
#include "erro_arquivo.hpp"

#include <fstream>
#include <sstream>

// Entrada no canto superior esquerdo e saída no inferior direito:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014. p. 372.
Labirinto::Labirinto(int linhas, int colunas)
    : grafo(linhas, colunas), entrada(0), saida(linhas * colunas - 1) {}

namespace {

bool lerLinha(std::istream& arquivo, std::string& texto, int& numLinha) {
    if (!std::getline(arquivo, texto)) {
        return false;
    }
    ++numLinha;
    return true;
}

bool simboloDaGrade(char c) {
    return c == simbolo::PAREDE || c == simbolo::PASSAGEM || c == simbolo::ENTRADA ||
           c == simbolo::SAIDA || c == simbolo::ENTRADA_E_SAIDA;
}

std::string naColuna(int c) {
    return " na coluna " + std::to_string(c + 1);
}

// Contas em long long contra o estouro de L * C:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014. p. 232.
// Passagem como aresta:
// SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 530.
// Invariante do laço da grade: as linhas 0 a r-1 estão validadas,
// e as passagens dessas linhas já são arestas do grafo.
// Complexidade: O(L * C) de tempo.
Labirinto lerLabirinto(std::istream& arquivo) {
    int numLinha = 0;
    std::string texto;
    if (!lerLinha(arquivo, texto, numLinha)) {
        throw ErroArquivo(0, "o arquivo está vazio");
    }
    std::istringstream cabecalho(texto);
    long long L = 0;
    long long C = 0;
    if (!(cabecalho >> L >> C)) {
        throw ErroArquivo(1, "o cabeçalho precisa ter dois inteiros, L e C");
    }
    std::string resto;
    if (cabecalho >> resto) {
        throw ErroArquivo(1, "texto a mais no cabeçalho: " + resto);
    }
    if (L < 1 || C < 1) {
        throw ErroArquivo(1, "L e C precisam ser maiores que zero");
    }
    if (L > Grafo::MAX_VERTICES || C > Grafo::MAX_VERTICES || L * C > Grafo::MAX_VERTICES) {
        throw ErroArquivo(1, "o labirinto tem mais de " + std::to_string(Grafo::MAX_VERTICES) + " células");
    }

    Labirinto lab(static_cast<int>(L), static_cast<int>(C));
    Grafo& g = lab.grafo;
    const int altura = 2 * g.linhas() + 1;
    const int largura = 2 * g.colunas() + 1;
    int entrada = -1;
    int saida = -1;

    for (int r = 0; r < altura; ++r) {
        if (!lerLinha(arquivo, texto, numLinha)) {
            throw ErroArquivo(numLinha + 1, "a grade tem " + std::to_string(r) + " linhas, e o cabeçalho pede " +
                                                std::to_string(altura));
        }
        if (static_cast<int>(texto.size()) != largura) {
            throw ErroArquivo(numLinha, "a linha tem " + std::to_string(texto.size()) +
                                            " caracteres, e o cabeçalho pede " + std::to_string(largura));
        }
        for (int c = 0; c < largura; ++c) {
            const char ch = texto[c];
            if (!simboloDaGrade(ch)) {
                throw ErroArquivo(numLinha, std::string("caractere inválido '") + ch + "'" + naColuna(c));
            }
            const bool borda = r == 0 || r == altura - 1 || c == 0 || c == largura - 1;
            if (borda || (r % 2 == 0 && c % 2 == 0)) {
                if (ch != simbolo::PAREDE) {
                    throw ErroArquivo(numLinha, (borda ? "borda sem '#'" : "canto entre células sem '#'") + naColuna(c));
                }
                continue;
            }
            if (r % 2 == 1 && c % 2 == 1) {
                if (ch == simbolo::PAREDE) {
                    throw ErroArquivo(numLinha, "célula com '#'" + naColuna(c));
                }
                const int v = g.vertice(r / 2, c / 2);
                if (ch == simbolo::ENTRADA || ch == simbolo::ENTRADA_E_SAIDA) {
                    if (entrada != -1) {
                        throw ErroArquivo(numLinha, "segunda entrada E" + naColuna(c));
                    }
                    entrada = v;
                }
                if (ch == simbolo::SAIDA || ch == simbolo::ENTRADA_E_SAIDA) {
                    if (saida != -1) {
                        throw ErroArquivo(numLinha, "segunda saída S" + naColuna(c));
                    }
                    saida = v;
                }
                continue;
            }
            if (ch == simbolo::PAREDE) {
                continue;
            }
            if (ch != simbolo::PASSAGEM) {
                throw ErroArquivo(numLinha, std::string("marca '") + ch + "' fora de uma célula" + naColuna(c));
            }
            const int u = r % 2 == 0 ? g.vertice(r / 2 - 1, c / 2) : g.vertice(r / 2, c / 2 - 1);
            g.inserirAresta(u, g.vertice(r / 2, c / 2));
        }
    }

    while (lerLinha(arquivo, texto, numLinha)) {
        if (!texto.empty()) {
            throw ErroArquivo(numLinha, "texto depois do fim da grade");
        }
    }
    if (entrada == -1) {
        throw ErroArquivo(0, "falta a entrada E");
    }
    if (saida == -1) {
        throw ErroArquivo(0, "falta a saída S");
    }
    lab.entrada = entrada;
    lab.saida = saida;
    return lab;
}

}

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
