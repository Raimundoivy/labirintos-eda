#ifndef RANKING_HPP
#define RANKING_HPP

#include "heap.hpp"
#include "mergesort.hpp"
#include <string>
#include <vector>

struct Jogador {
    int id;
    std::string nome;
    int pontuacao;
};

struct CompJogador {
    bool operator()(const Jogador& a, const Jogador& b) const {
        return a.pontuacao > b.pontuacao;
    }
};

class Ranking {
    private:
    std::vector<int> pos;
    Heap<Jogador, CompJogador> heap;

    public:
    
    Ranking() : heap([this](const Jogador& j, int novoIndice) {pos[j.id] = novoIndice;}) {}

    int inserir(const std::string& nome, int pontuacao);
    Jogador extrairMaximo();
    void alterarPontuacao(int id, int novaPontuacao);
    std::vector<Jogador> top10() const;
    std::vector<Jogador> rankingCompleto() const;
    bool carregarArquivo(const std::string& caminho, std::string& erro);  
    int tamanho() const { return heap.tamanho(); } 
    bool vazio() const { return heap.vazia(); }
};

#endif