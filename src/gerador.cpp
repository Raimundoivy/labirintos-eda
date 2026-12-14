#include "gerador.hpp"
#include <random>
#include <fstream>
#include <set>

namespace {

    int sortearInt(std::mt19937& rng, int min, int max) {
        uint32_t intervalo = static_cast<uint32_t>(max - min + 1);
        return min + static_cast<int>(rng() % intervalo);
    }

}

namespace gerador {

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

    bool gerarLoja(const std::string& caminho, int qtdMoedas, int qtdValores, unsigned semente, int moedaMax, int valorMax){
        if (qtdMoedas <= 0 || qtdValores <= 0 || moedaMax < qtdMoedas || valorMax < 0) {
            return false;
        }

        std::ofstream arq(caminho);
        if (!arq.is_open()) {
            return false;
        }

        std::mt19937 rng(semente);

        std::set<int> moedas;
        moedas.insert(1);
        while (static_cast<int>(moedas.size()) < qtdMoedas) {
            moedas.insert(sortearInt(rng, 2, moedaMax));
        }

        bool primeiro = true;
        for (int m : moedas) {
            if (!primeiro) {
                arq << ' ';
            }
            arq << m;
            primeiro = false;
        }
        arq << '\n';

        for (int i = 0; i < qtdValores; ++i) {
            if (i > 0) {
                arq << ' ';
            }
            arq << sortearInt(rng, 0, valorMax);
        }
        arq << '\n';

        return arq.good();
    };
}