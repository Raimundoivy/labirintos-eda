#include "ranking.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

void testarOperacoesBasicas() {
    Ranking r;

    int idAna = r.inserir("Ana", 100);
    int idBeto = r.inserir("Beto", 300);
    int idCarla = r.inserir("Carla", 200);

    // Sobe Ana para o topo e derruba Beto para o fim
    r.alterarPontuacao(idAna, 400);
    r.alterarPontuacao(idBeto, 50);

    Jogador j1 = r.extrairMaximo();
    assert(j1.id == idAna && j1.nome == "Ana" && j1.pontuacao == 400);

    Jogador j2 = r.extrairMaximo();
    assert(j2.id == idCarla && j2.nome == "Carla" && j2.pontuacao == 200);

    Jogador j3 = r.extrairMaximo();
    assert(j3.id == idBeto && j3.nome == "Beto" && j3.pontuacao == 50);

    // Alterar jogador ja removido deve lancar excecao
    bool lancou = false;
    try {
        r.alterarPontuacao(idAna, 999);
    } catch (const std::out_of_range&) {
        lancou = true;
    }
    assert(lancou);
}

void testarTop10EDesempate() {
    Ranking r;

    for (int i = 1; i <= 9; ++i) {
        r.inserir("P" + std::to_string(i), i * 10);
    }
    // Tres empatados no topo fora de ordem alfabetica
    r.inserir("Zeca", 500);
    r.inserir("Bruno", 500);
    r.inserir("Alice", 500);

    std::vector<Jogador> top = r.top10();
    assert(top.size() == 10);
    assert(top[0].pontuacao == 500);
    assert(top[9].pontuacao == 30);

    // Ranking completo nao pode ter sido destruido pelo top10 e deve desempatar por nome
    std::vector<Jogador> completo = r.rankingCompleto();
    assert(completo.size() == 12);
    assert(completo[0].nome == "Alice" && completo[0].pontuacao == 500);
    assert(completo[1].nome == "Bruno" && completo[1].pontuacao == 500);
    assert(completo[2].nome == "Zeca" && completo[2].pontuacao == 500);
    assert(completo[11].pontuacao == 10);
}

void testarCarregarArquivo() {
    const std::string arqValido = "tmp_jogadores_ok.txt";
    const std::string arqInvalido = "tmp_jogadores_ruim.txt";

    {
        std::ofstream out(arqValido);
        out << "3\nAna 150\nBeto 320\nCarla 150\n";
    }
    {
        std::ofstream out(arqInvalido);
        out << "3\nAna 150\nBeto texto_invalido\n";
    }

    Ranking r;
    std::string erro;

    assert(r.carregarArquivo(arqValido, erro) == true);
    assert(erro.empty());

    // Testa se o constroiHeap + [this] sincronizou o vetor pos corretamente
    r.alterarPontuacao(0, 500); // id 0 = Ana
    Jogador topo = r.extrairMaximo();
    assert(topo.nome == "Ana" && topo.pontuacao == 500);

    // Arquivo malformado deve falhar sem apagar os dados anteriores
    assert(r.carregarArquivo(arqInvalido, erro) == false);
    assert(!erro.empty());
    assert(r.rankingCompleto().size() == 2);

    std::remove(arqValido.c_str());
    std::remove(arqInvalido.c_str());
}

int main() {
    testarOperacoesBasicas();
    testarTop10EDesempate();
    testarCarregarArquivo();

    std::cout << "teste_ranking: ok\n";

    return 0;
}