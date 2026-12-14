#include "leitores.hpp"
#include "labirinto.hpp"

#include <fstream>
#include <limits>
#include <sstream>

namespace {

const int SEM_LIMITE = std::numeric_limits<int>::max();

struct Arquivo {
    std::ifstream entrada;
    int numero = 0;
};

void recusar(const Arquivo& arquivo, const std::string& motivo) {
    throw ErroArquivo(arquivo.numero, motivo);
}

// Lê a próxima linha e converte cada campo, separado por espaços, para T.
// Invariante do laço: numeros guarda, em ordem, os campos já lidos da linha, todos válidos.
// Complexidade: Θ(k) de tempo, com k caracteres na linha.
template <typename T>
std::vector<T> lerLinha(Arquivo& arquivo, const std::string& oQue) {
    std::string texto;
    if (std::getline(arquivo.entrada, texto)) {
        ++arquivo.numero;
    } else {
        throw ErroArquivo(arquivo.numero + 1, "falta " + oQue);
    }

    std::istringstream campos(texto);
    std::vector<T> numeros;
    std::string campo;
    while (campos >> campo) {
        std::istringstream conversor(campo);
        T valor{};
        if (conversor >> valor && conversor.eof()) {
            numeros.push_back(valor);
        } else {
            recusar(arquivo, "número inválido: " + campo);
        }
    }
    return numeros;
}

void conferirFim(Arquivo& arquivo) {
    std::string texto;
    if (std::getline(arquivo.entrada, texto)) {
        throw ErroArquivo(arquivo.numero + 1, "texto depois do fim do arquivo");
    }
}

// Invariante do laço: os valores antes de v estão entre minimo e maximo.
// Complexidade: Θ(k) de tempo, com k valores.
bool foraDoIntervalo(const std::vector<int>& valores, int minimo, int maximo) {
    for (int v : valores) {
        if (v < minimo || v > maximo) {
            return true;
        }
    }
    return false;
}

std::vector<int> linhaDaGrade(Arquivo& arquivo, int C, int maximo) {
    const std::vector<int> linha = lerLinha<int>(arquivo, "uma linha da grade");
    if (static_cast<int>(linha.size()) != C) {
        recusar(arquivo, "a linha tem " + std::to_string(linha.size()) + " valores, e o cabeçalho pede " + std::to_string(C));
    }
    if (foraDoIntervalo(linha, 0, SEM_LIMITE)) {
        recusar(arquivo, "o valor de uma moeda não pode ser negativo");
    }
    if (foraDoIntervalo(linha, 0, maximo)) {
        recusar(arquivo, "o valor de uma moeda não pode passar de " + std::to_string(maximo) + " nesta grade");
    }
    return linha;
}

Item linhaDoItem(Arquivo& arquivo) {
    const std::vector<double> xy = lerLinha<double>(arquivo, "a linha x y de um item");
    if (xy.size() != 2) {
        recusar(arquivo, "a linha de um item precisa ser x y");
    }
    return {xy[0], xy[1]};
}

}

// Complexidade: Θ(L * C) de tempo e de espaço.
std::vector<std::vector<int>> lerMoedas(const std::string& caminho) {
    Arquivo arquivo{std::ifstream(caminho)};
    if (arquivo.entrada.fail()) {
        recusar(arquivo, "não foi possível abrir o arquivo");
    }
    const std::vector<int> cabecalho = lerLinha<int>(arquivo, "o cabeçalho L C");
    if (cabecalho.size() != 2 || foraDoIntervalo(cabecalho, 1, SEM_LIMITE)) {
        recusar(arquivo, "o cabeçalho precisa ser L C, com L e C maiores que zero");
    }
    const long long celulasDaRota = static_cast<long long>(cabecalho[0]) + cabecalho[1] - 1;
    const int maximo = static_cast<int>(SEM_LIMITE / celulasDaRota);
    std::vector<std::vector<int>> grade;
    while (static_cast<int>(grade.size()) < cabecalho[0]) {
        grade.push_back(linhaDaGrade(arquivo, cabecalho[1], maximo));
    }
    conferirFim(arquivo);
    return grade;
}

// Complexidade: Θ(m + k) de tempo e de espaço, com m moedas e k valores de troco.
Loja lerLoja(const std::string& caminho) {
    Arquivo arquivo{std::ifstream(caminho)};
    if (arquivo.entrada.fail()) {
        recusar(arquivo, "não foi possível abrir o arquivo");
    }
    Loja loja;
    loja.moedas = lerLinha<int>(arquivo, "a linha com os valores das moedas");
    if (loja.moedas.empty() || foraDoIntervalo(loja.moedas, 1, SEM_LIMITE)) {
        recusar(arquivo, "as moedas precisam ser inteiros maiores que zero");
    }
    loja.valores = lerLinha<int>(arquivo, "a linha com os valores de troco");
    if (loja.valores.empty() || foraDoIntervalo(loja.valores, 0, LIMITE_TROCO)) {
        recusar(arquivo, "os valores de troco precisam ser inteiros entre 0 e " + std::to_string(LIMITE_TROCO));
    }
    conferirFim(arquivo);
    return loja;
}

// Complexidade: Θ(n) de tempo e de espaço.
std::vector<Item> lerItens(const std::string& caminho) {
    Arquivo arquivo{std::ifstream(caminho)};
    if (arquivo.entrada.fail()) {
        recusar(arquivo, "não foi possível abrir o arquivo");
    }
    const std::vector<int> cabecalho = lerLinha<int>(arquivo, "a linha com n");
    if (cabecalho.size() != 1 || cabecalho[0] < 0) {
        recusar(arquivo, "a primeira linha precisa ser n, com n maior ou igual a zero");
    }
    std::vector<Item> itens;
    while (static_cast<int>(itens.size()) < cabecalho[0]) {
        itens.push_back(linhaDoItem(arquivo));
    }
    conferirFim(arquivo);
    return itens;
}
