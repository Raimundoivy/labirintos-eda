#include "gerador.hpp"
#include <random>
#include <fstream>

namespace {

    int sortearInt(std::mt19937& rng, int min, int max) {
        uint32_t intervalo = static_cast<uint32_t>(max - min + 1);
        return min + static_cast<int>(rng() % intervalo);
    }

}

namespace gerador {

    // Invariante do laço: o arquivo tem a linha de k e os jogadores 1 a i - 1.
    // Complexidade: Θ(k) de tempo, para k jogadores.
    bool gerarJogadores(const std::string& caminho, int qtd, unsigned semente){
        if (qtd < 0) {
            return false;
        }

        std::ofstream arq(caminho);
        if (!arq.is_open()) {
            return false;
        }

        std::mt19937 rng(semente);
        arq << qtd << '\n';

        for (int i = 1; i <= qtd; ++i) {
            int pontuacao = sortearInt(rng, 0, 1000);
            arq << "Jogador_" << i << ' ' << pontuacao << '\n';
        }

        return arq.good();
    };

    // Invariante do laço: o arquivo tem a linha de k e os i primeiros eventos, nenhum na entrada nem na saída quando L * C > 2.
    // Complexidade: Θ(k) de tempo esperado, para k eventos.
    bool gerarEventos(const std::string& caminho, int qtd, int linhas, int colunas, unsigned semente, int turnoMax){
        if (qtd < 0 || linhas <= 0 || colunas <= 0 || turnoMax < 1) {
            return false;
        }

        std::ofstream arq(caminho);
        if (!arq.is_open()) {
            return false;
        }

        const char* tipos[] = {"ARMADILHA", "MELHORA", "DICA"};
        std::mt19937 rng(semente);

        arq << qtd << '\n';
            for (int i = 0; i < qtd; ++i) {
                int turno = sortearInt(rng, 1, turnoMax);
                const char* tipo = tipos[sortearInt(rng, 0, 2)];

                int linha = 0;
                int coluna = 0;
                do {
                    linha = sortearInt(rng, 0, linhas - 1);
                    coluna = sortearInt(rng, 0, colunas - 1);
                } while (linhas * colunas > 2 &&
                        ((linha == 0 && coluna == 0) ||
                        (linha == linhas - 1 && coluna == colunas - 1)));

                arq << turno << ' ' << tipo << ' ' << linha << ' ' << coluna << '\n';
            }

            return arq.good();
    };

    // Invariante do laço: o arquivo tem a linha de L e C e as i primeiras linhas da grade.
    // Complexidade: Θ(L * C) de tempo.
    bool gerarMoedas(const std::string& caminho, int linhas, int colunas, unsigned semente, int valorMax){
        if (linhas <= 0 || colunas <= 0 || valorMax < 0) {
            return false;
        }

        std::ofstream arq(caminho);
        if (!arq.is_open()) {
            return false;
        }

        std::mt19937 rng(semente);
        arq << linhas << ' ' << colunas << '\n';

        for (int i = 0; i < linhas; ++i) {
            for (int j = 0; j < colunas; ++j) {
                if (j > 0) {
                    arq << ' ';
                }
                // 50% de chance de ser 0, outros 50 de ser de 1 à valorMax
                int valor = 0;
                if (valorMax > 0 && sortearInt(rng, 0, 1) == 1) {
                    valor = sortearInt(rng, 1, valorMax);
                }
                arq << valor;
            }
            arq << '\n';
        }

        return arq.good();
    };

    // Invariante do laço: o arquivo tem a linha de n e os i primeiros itens.
    // Complexidade: Θ(n) de tempo, para n itens.
    bool gerarItens(const std::string& caminho, int qtd, double limiteCoord, unsigned semente){
        if (qtd < 0 || limiteCoord <= 0.0) {
            return false;
        }

        std::ofstream arq(caminho);
        if (!arq.is_open()) {
            return false;
        }

        std::mt19937 rng(semente);
        int maxDecimos = static_cast<int>(limiteCoord * 10.0);

        arq << qtd << '\n';
        for (int i = 0; i < qtd; ++i) {
            double x = sortearInt(rng, 0, maxDecimos) / 10.0;
            double y = sortearInt(rng, 0, maxDecimos) / 10.0;
            arq << x << ' ' << y << '\n';
        }

        return arq.good();
    };
}
