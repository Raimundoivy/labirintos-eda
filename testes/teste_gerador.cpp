#include "gerador.hpp"
#include "ranking.hpp"
#include "leitores.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

std::string lerArquivoInteiro(const std::string& caminho) {
    std::ifstream in(caminho);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void testarJogadores() {
    const std::string arq1 = "tmp_gen_jogadores_1.txt";
    const std::string arq2 = "tmp_gen_jogadores_2.txt";

    assert(gerador::gerarJogadores(arq1, -1, 42) == false);
    assert(gerador::gerarJogadores(arq1, 15, 42) == true);
    assert(gerador::gerarJogadores(arq2, 15, 42) == true);

    // Mesma semente deve gerar arquivos identicos
    assert(lerArquivoInteiro(arq1) == lerArquivoInteiro(arq2));

    Ranking r;
    std::string erro;
    assert(r.carregarArquivo(arq1, erro) == true);
    assert(erro.empty());
    assert(r.rankingCompleto().size() == 15);

    std::remove(arq1.c_str());
    std::remove(arq2.c_str());
}

void testarEventos() {
    const std::string arq = "tmp_gen_eventos.txt";

    assert(gerador::gerarEventos(arq, 10, 0, 5, 7) == false);
    assert(gerador::gerarEventos(arq, 10, 5, 5, 7, 0) == false);
    assert(gerador::gerarEventos(arq, 20, 8, 10, 7, 50) == true);

    std::ifstream in(arq);
    std::string linha;
    assert(std::getline(in, linha));

    int qtd = 0;
    std::istringstream issQtd(linha);
    assert((issQtd >> qtd) && qtd == 20);

    for (int i = 0; i < qtd; ++i) {
        assert(std::getline(in, linha));
        int turno = 0, l = 0, c = 0;
        std::string tipo, sobra;
        std::istringstream iss(linha);

        assert((iss >> turno >> tipo >> l >> c) && !(iss >> sobra));
        assert(turno >= 1 && turno <= 50);
        assert(tipo == "ARMADILHA" || tipo == "MELHORA" || tipo == "DICA");
        assert(l >= 0 && l < 8 && c >= 0 && c < 10);
        assert(!(l == 0 && c == 0));
        assert(!(l == 7 && c == 9));
    }
    assert(!std::getline(in, linha)); // Nenhuma linha extra no final

    std::remove(arq.c_str());
}

void testarMoedas() {
    const std::string arq = "tmp_gen_moedas.txt";

    assert(gerador::gerarMoedas(arq, 0, 5, 99) == false);
    assert(gerador::gerarMoedas(arq, 6, 8, 99, -1) == false);
    assert(gerador::gerarMoedas(arq, 6, 8, 99, 9) == true);

    std::vector<std::vector<int>> grade = lerMoedas(arq);
    assert(grade.size() == 6);
    for (const auto& linha : grade) {
        assert(linha.size() == 8);
        for (int v : linha) {
            assert(v >= 0 && v <= 9);
        }
    }

    std::remove(arq.c_str());
}

void testarItens() {
    const std::string arq = "tmp_gen_itens.txt";

    assert(gerador::gerarItens(arq, -1, 50.0, 123) == false);
    assert(gerador::gerarItens(arq, 10, 0.0, 123) == false);
    assert(gerador::gerarItens(arq, 25, 50.0, 123) == true);

    std::vector<Item> itens = lerItens(arq);
    assert(itens.size() == 25);

    std::remove(arq.c_str());
}

void testarLoja() {
    const std::string arq = "tmp_gen_loja.txt";

    // Pede 5 moedas distintas com valor maximo 4 -> impossivel, deve falhar
    assert(gerador::gerarLoja(arq, 5, 6, 55, 4, 100) == false);
    assert(gerador::gerarLoja(arq, 4, 6, 55, 30, 100) == true);

    Loja loja = lerLoja(arq);
    assert(loja.moedas.size() == 4);
    assert(loja.moedas[0] == 1);
    for (size_t i = 0; i < loja.moedas.size(); ++i) {
        assert(loja.moedas[i] >= 1 && loja.moedas[i] <= 30);
        if (i > 0) {
            assert(loja.moedas[i] > loja.moedas[i - 1]); // Sem duplicatas
        }
    }

    assert(loja.valores.size() == 6);
    for (int v : loja.valores) {
        assert(v >= 0 && v <= 100);
    }

    std::remove(arq.c_str());
}

int main() {
    testarJogadores();
    testarEventos();
    testarMoedas();
    testarItens();
    testarLoja();

    std::cout << "teste_gerador: ok\n";

    return 0;
}