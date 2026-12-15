#include "ranking.hpp"
#include <fstream> 
#include <sstream>

// Complexidade: O(lg k) de tempo, para k jogadores.
int Ranking :: inserir(const std::string &nome, int pontuacao){
    int id = static_cast<int>(pos.size());
    pos.push_back(-1);
    heap.inserir(Jogador{id, nome, pontuacao});
    return id;
};

// Complexidade: O(lg k) de tempo, para k jogadores.
Jogador Ranking :: extrairMaximo(){
    Jogador melhor = heap.extrairTopo();
    pos[melhor.id] = -1;
    return melhor;
};

// Complexidade: O(lg k) de tempo, para k jogadores.
void Ranking :: alterarPontuacao(int id, int novaPontuacao){
    if (id < 0 || id >= static_cast<int>(pos.size()) || pos[id] == -1) {
        throw std::out_of_range("Jogador inexistente ou ja removido do ranking");
    }

    int idx = pos[id];
    Jogador atualizado = heap.em(idx);
    atualizado.pontuacao = novaPontuacao;
    heap.atualizar(idx, atualizado);
};

// Invariante do laço: resultado guarda os i jogadores de maior pontuação, em ordem decrescente.
// Complexidade: Θ(k) de tempo e de espaço, para k jogadores, pela cópia do heap.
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

// Invariante do laço: resultado está em ordem decrescente de pontuação, e os empates em resultado[0..i-1]
// já estão ordenados por nome e id.
// Complexidade: Θ(k lg k) de tempo e Θ(k) de espaço, para k jogadores.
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

// Invariante do laço: carregados guarda os i jogadores das linhas 2 a i + 1, na ordem do arquivo.
// Complexidade: Θ(k) de tempo e de espaço, para k jogadores, com o heap montado de baixo para cima.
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