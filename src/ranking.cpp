#include "ranking.hpp"
#include <fstream> 
#include <sstream>

int Ranking :: inserir(const std::string &nome, int pontuacao){
    int id = static_cast<int>(pos.size());
    pos.push_back(-1);
    heap.inserir(Jogador{id, nome, pontuacao});
    return id;
};

Jogador Ranking :: extrairMaximo(){
    Jogador melhor = heap.extrairTopo();
    pos[melhor.id] = -1;
    return melhor;
};

void Ranking :: alterarPontuacao(int id, int novaPontuacao){
    if (id < 0 || id >= static_cast<int>(pos.size()) || pos[id] == -1) {
        throw std::out_of_range("Jogador inexistente ou ja removido do ranking");
    }

    int idx = pos[id];
    Jogador atualizado = heap.em(idx);
    atualizado.pontuacao = novaPontuacao;
    heap.atualizar(idx, atualizado);
};

std::vector<Jogador> Ranking :: top10() const {
    Heap<Jogador, CompJogador> copia(heap.dados());
    std::vector<Jogador> resultado;
    resultado.reserve(10);

    int limite = copia.tamanho() < 10 ? copia.tamanho() : 10;

    for (int i = 0; i<limite; i++){
        resultado.push_back(copia.extrairTopo());
    }

    return resultado;
};

std::vector<Jogador> Ranking :: rankingCompleto() const {
    Heap<Jogador, CompJogador> copia(heap.dados());
    copia.heapSort();

    const std::vector<Jogador>& ordenadoCrescente = copia.dados();
    int n = static_cast<int>(ordenadoCrescente.size());

    std::vector<Jogador> resultado;
    resultado.reserve(n);
    for (int i = n - 1; i >= 0; --i) {
        resultado.push_back(ordenadoCrescente[i]);
    }

    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n && resultado[j].pontuacao == resultado[i].pontuacao) {
            ++j;
        }

        if (j - i > 1) {
            std::vector<Jogador> empatados(resultado.begin() + i, resultado.begin() + j);
            mergesort(empatados, [](const Jogador& a, const Jogador& b) {
                if (a.nome != b.nome) {
                    return a.nome < b.nome;
                }
                return a.id < b.id;
            });
            for (int k = 0; k < j - i; ++k) {
                resultado[i + k] = std::move(empatados[k]);
            }
        }
        i = j;
    }

    return resultado;
};

bool Ranking :: carregarArquivo(const std::string& caminho, std::string& erro){
    std::ifstream arq(caminho);
    if (!arq.is_open()) {
        erro = "Nao foi possivel abrir o arquivo: " + caminho;
        return false;
    }

    std::string linha;
    if (!std::getline(arq, linha)) {
        erro = "Arquivo vazio";
        return false;
    }

    int k = 0;
    std::string sobra;
    std::istringstream issK(linha);
    if (!(issK >> k) || (issK >> sobra) || k < 0) {
        erro = "Primeira linha invalida: esperado um inteiro nao-negativo.";
        return false;
    }

    std::vector<Jogador> carregados;
    carregados.reserve(static_cast<size_t>(k));

    for (int i = 0; i < k; ++i) {
        if (!std::getline(arq, linha)) {
            erro = "Arquivo incompleto: esperados " + std::to_string(k) + " jogadores, mas ha apenas " + std::to_string(i) + ".";
            return false;
        }

        std::string nome;
        int pontuacao = 0;
        std::istringstream iss(linha);
        if (!(iss >> nome >> pontuacao) || (iss >> sobra)) {
            erro = "Linha " + std::to_string(i + 2) + " malformada: esperado 'nome pontuacao'.";
            return false;
        }

        carregados.push_back(Jogador{i, nome, pontuacao});
    }

    while (std::getline(arq, linha)) {
        std::istringstream iss(linha);
        if (iss >> sobra) {
            erro = "Arquivo possui dados extras alem dos " + std::to_string(k) + " jogadores informados.";
            return false;
        }
    }

    pos.assign(static_cast<size_t>(k), -1);
    heap = Heap<Jogador, CompJogador>(carregados, [this](const Jogador& j, int novoIndice) {
        pos[j.id] = novoIndice;
    });

    erro.clear();
    return true;
};